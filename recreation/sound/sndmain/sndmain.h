#pragma once

#include "common/fwd.h"
#include "common/math/vector3d.h"
#include "engine/fwd.h"
#include "platform/audiodevice.h"
#include "platform/fwd.h"
#include "sound/fwd.h"
#include "sound/sndmain/reverbsettings.h"
#include "sound/sndmain/sampleinfo.h"
#include "sound/sndmain/sfxanalyzer.h"
#include "sound/sndmain/sfxoptions.h"
#include "sound/sndmain/sfxplayer.h"
#include "sound/sndmain/sfxsample.h"
#include "sound/sndmain/sfxslot.h"
#include "sound/sndmain/sounddeviceinfo.h"
#include "sound/sndmain/soundmemorystats.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <ctime>
#include <functional>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::sound {

// The sound system: the sounds playing and the samples they play from, the output device and its
// format, and the listener. The original's sndmain.cpp, whose globals are these members.
//
// Everything runs on the game thread except readFrames, which the audio device calls on its own:
// pollAllSfxSlots works out each voice's volumes and pitch once a frame, and the mixer plays them.
class CSndMain : public platform::IAudioSource, public ISfxPlayer {
public:
    static constexpr std::size_t kSlotCount = 64;
    static constexpr std::size_t kSampleCount = 64;
    // Channels group sounds under one volume and one switch.
    static constexpr int kMaxSfxChannels = 32;

    // local_time stamps the sound error log.
    CSndMain(const engine::CDosIo &dos_io, platform::IFileSystem &file_system,
             platform::IAudioDevice &audio_device, engine::CConsole &console,
             std::function<std::tm()> local_time);
    ~CSndMain() override;
    CSndMain(const CSndMain &) = delete;
    CSndMain &operator=(const CSndMain &) = delete;
    CSndMain(CSndMain &&) = delete;
    CSndMain &operator=(CSndMain &&) = delete;

    // The options the next startSfx takes, on top of a stack eight deep.
    void setNextSfxStaticPosition(double pos_x, double pos_y, double pos_z);
    void setNextSfxTrackedFloatPosition(const common::CVector3f *position_source_ptr) override;
    void setNextSfxTrackedVelocity1(const common::CVector3f *velocity_source_ptr);
    void setNextSfxVolume(float volume) override;
    void setNextSfxBaseFrequency(float base_frequency) override;
    void setNextSfxChannel(int channel_index);
    void setNextSfxDelay(double delay_seconds);
    void setNextSfxFlags(std::uint32_t flags);
    // Whoever starts it, for unbindSfx.
    void setNextSfxUserData(const void *user_data);
    void setNextSfxFlagBits(std::uint32_t flag_mask);
    void setNextSfxTriggerTime(double playback_position,
                               EPlaybackPosType playback_position_type) override;
    void pushSfxOptions() override;
    void popSfxOptions() override;

    // A handle for the sound, or 0 when it isn't playing: sound is off, its channel is, every
    // slot is busy, or the sample can't be had. A handle goes stale once the sound ends.
    std::uint32_t startSfx(std::string_view filename) override;
    [[nodiscard]] bool isSfxPlaying(std::uint32_t sfx_handle) override;
    [[nodiscard]] std::optional<CSampleInfo> getSfxSampleInfo(std::uint32_t sfx_handle);
    // -1 when the sound isn't playing.
    [[nodiscard]] double getSfxPlaybackPosition(std::uint32_t sfx_handle,
                                                EPlaybackPosType output_format);
    // Each false when the sound isn't playing.
    bool setSfxPosition(std::uint32_t sfx_handle, double pos_x, double pos_y, double pos_z);
    bool setSfxTrackedFloatPosition(std::uint32_t sfx_handle,
                                    const common::CVector3f *position_source_ptr);
    bool setSfxTrackedFloatVelocity(std::uint32_t sfx_handle,
                                    const common::CVector3f *velocity_source_ptr);
    bool setSfxVolume(std::uint32_t sfx_handle, float volume) override;
    bool setSfxBaseFrequency(std::uint32_t sfx_handle, float base_frequency) override;
    bool killSfx(std::uint32_t sfx_handle) override;
    // Moves the volume to target_volume over fade_duration seconds, then stops it if asked.
    bool setSfxFade(std::uint32_t sfx_handle, float target_volume, float fade_duration,
                    bool stop_after_fade);
    void killAllSfx();
    // Every sound playing kept where it is, neither worked out nor heard, until release; one
    // killed by its handle meanwhile stays gone.
    void holdAllSfx();
    // Every sound started since the hold stopped, and the held ones go on from where they were.
    // One lost meanwhile (the output reset or muted, its channel off) starts again from there, in
    // its own slot under its own handle, unless its channel or the output is still off.
    void releaseHeldSfx();
    // Every sound playing that isn't held stopped.
    void killUnheldSfx();
    // As what they follow goes: the sounds following the source, and every sound the user data
    // started, stay where they last were, and that user data is forgotten.
    void unbindSfx(const void *user_data, const common::CVector3f *source);
    // Walks the playing sounds; 0 after the last.
    [[nodiscard]] std::uint32_t getFirstActiveSfx() const;
    [[nodiscard]] std::uint32_t getNextActiveSfx(std::uint32_t current_sfx_handle) const;
    [[nodiscard]] int countActiveSfx() const;
    // Advances every sound by delta_time seconds, capped at a quarter of a second.
    void pollAllSfxSlots(float delta_time);

    void setSfxChannelVol(int channel_index, float volume);
    [[nodiscard]] float getSfxChannelVol(int channel_index) const;
    // How many channels the INI keeps a volume and switch for.
    void setNumberOfSfxChannels(int channel_count);
    // Switching a channel off stops what plays on it.
    void enableSfxChannel(int channel_index, bool enable_state);
    [[nodiscard]] bool isSfxChannelEnabled(int channel_index) const;
    [[nodiscard]] bool isSoundMuted() const;
    // Muting stops every sound and the output.
    void setSoundMuted(bool muted);
    // The enhanced game's level for movies, 0 to 1 in hundredths. It is no channel's: a movie's
    // sound is speech, score and effects mixed together.
    [[nodiscard]] float getMovieVolume() const;
    void setMovieVolume(float volume);
    // The reverb every sound is heard in, kept over the output's restarts.
    void setReverb(const SReverbSettings &settings);
    [[nodiscard]] const SReverbSettings &getReverb() const;
    // The enhanced game's switch for it; off, the reverb asked for is still kept.
    [[nodiscard]] bool isReverbEnabled() const;
    void enableReverb(bool enable_state);

    // The listener, in feet; front, up and right are its axes.
    void set3DListenerPos(double pos_x, double pos_y, double pos_z);
    void set3DListenerOrient(double front_x, double front_y, double front_z, double up_x,
                             double up_y, double up_z, double right_x, double right_y,
                             double right_z);
    void set3DListenerVelocity(double x_velocity, double y_velocity, double z_velocity);
    [[nodiscard]] bool isWithinListenerRadius(double pos_x, double pos_y, double pos_z,
                                              double radius) const override;
    [[nodiscard]] const common::CVector3d &getListenerPosition() const;
    [[nodiscard]] const common::CVector3d &getListenerVelocity() const;
    // Where the output channel's ear is, from calculateVirtualSpeakerPositions.
    [[nodiscard]] const common::CVector3d &getSpeakerPosition(std::size_t channel) const;

    // A loaded sample's info, or the file's; nothing when there is no such file.
    [[nodiscard]] std::optional<CSampleInfo> getSampleInfo(std::string_view sample_name);
    void freeAllSamples();
    [[nodiscard]] SSoundMemoryStats getSoundMemoryStats() const;
    // Frees samples nothing plays until requested_bytes more would fit the budget; false when
    // they wouldn't even then.
    bool ensureSoundMemoryAvailable(std::size_t requested_bytes);

    void resetSoundSystemDefaults();
    void shutdownSoundSystem();
    // Starts the output on the selected device, or stops it while muted. False when it can't.
    bool enableSoundSystem();
    // A device has been picked and initialized.
    [[nodiscard]] bool isSoundSystemActive() const;
    // The output is running.
    [[nodiscard]] bool isSoundBusy() const;
    // Stops every sound and the output.
    void resetSoundDevice();
    void closeSoundDevice();
    // Takes up the selected device, or the default when none is.
    void initializeSoundDevice();
    // A device that doesn't exist picks the default; choosing while one is open is fatal.
    void selectSoundDevice(int device_id);
    [[nodiscard]] int getSoundDeviceCount();
    // Asking for one that doesn't exist is fatal.
    [[nodiscard]] SSoundDeviceInfo getSoundDeviceInfo(int device_id);
    [[nodiscard]] int getCurrentSoundDevice() const;
    // Changing it while the output runs is fatal. False when the device won't open in it.
    bool setSoundOutputMode(int bits_per_sample, int channels, int sample_rate);
    [[nodiscard]] int getAudioBitDepth() const;
    [[nodiscard]] int getAudioSampleRate() const;
    [[nodiscard]] int getAudioChannelCount() const;
    void setAudioBitDepth(int bit_depth);
    void setAudioChannelCount(int channel_count);
    void setAudioSampleRate(int sample_rate);
    void readIni(const engine::CIniFile &ini_file);
    void writeIni(engine::CIniFile &ini_file);
    // To the console, and with the device's settings to sounderr.txt.
    void logSoundError(std::string_view message);
    // How loud the output channel was between the two frequencies in the last moment mixed, for
    // the Sound Options' spectrum; about 0..1.
    [[nodiscard]] float analyzeFrequencyBand(int channel, float freq_start_hz, float freq_end_hz);

    void readFrames(std::span<float> frames) override;

private:
    // A held sound as the hold found it, to start again should the output lose it.
    struct SHeldSfx {
        std::size_t index = 0;
        int playback_state = 0;
        std::string name;
        CSfxOptions options;
        float fade_target_volume = 0.0F;
        float fade_time_remaining = -1.0F;
        bool stop_after_fade = false;
    };

    void calculateVirtualSpeakerPositions();
    void updateMixerReverb();
    // Gives the slot the options and the sample, at the options' position and unfaded; false,
    // reported, when the sample can't be had.
    bool loadSfx(std::size_t index, std::string_view filename, const CSfxOptions &options);
    // Works out the slot's volumes and pitch and gives it a voice.
    void playSfx(CSfxSlot &slot);
    void restartHeldSfx(const SHeldSfx &held);
    [[nodiscard]] CSfxSlot *getSfxSlotFromHandle(std::uint32_t sfx_handle);
    [[nodiscard]] const CSfxSlot *findActiveSfx(std::size_t first_index) const;
    [[nodiscard]] std::uint32_t getSfxHandle(const CSfxSlot &slot) const;
    // Changes a playing sound and works out its volumes and pitch again.
    bool updateSfx(std::uint32_t sfx_handle, const std::function<void(CSfxSlot &)> &change);
    [[nodiscard]] CSfxSample &findFreeSfxSample();
    [[nodiscard]] CSfxSample *getSfxSample(std::string_view filename);
    [[nodiscard]] CSfxSample *openStreamingSample(std::string_view filename, std::size_t slot);
    bool loadSampleData(CSfxSample &sample, std::string_view filename);
    bool parseWavFile(std::string_view file, std::size_t &data_offset, CSampleInfo &sample_info);
    [[nodiscard]] static int findBestSoundDevice();
    void readMixerSettings(const engine::CIniFile &ini_file);
    [[nodiscard]] CSfxOptions &getNextSfxOptions();
    static void checkSfxChannel(std::string_view function, int channel_index);

    const engine::CDosIo &dos_io_;
    platform::IFileSystem &file_system_;
    platform::IAudioDevice &audio_device_;
    engine::CConsole &console_;
    std::function<std::tm()> local_time_;

    std::array<CSfxOptions, 8> sfx_options_;
    std::size_t sfx_last_slot_ = 0;
    std::array<CSfxSample, kSampleCount> sfx_samples_;
    std::size_t last_sample_access_index_ = 0;
    std::size_t maximum_sound_memory_budget_ = 0x400000;
    // Declared after the samples and before the slots: the voices play from one and in the other.
    std::unique_ptr<CSfxMixer> mixer_;
    std::array<CSfxSlot, kSlotCount> sfx_slots_;
    int sfx_playback_state_counter_ = 1;
    std::vector<SHeldSfx> held_sfx_;

    std::array<float, kMaxSfxChannels> sfx_channel_volumes_{};
    std::array<bool, kMaxSfxChannels> sfx_channel_enabled_{};
    int max_sound_channels_ = kMaxSfxChannels;
    bool sound_muted_ = false;
    // As the INI's MovieVolume stores it.
    static constexpr int kFullMovieVolumePercent = 100;
    int movie_volume_percent_ = kFullMovieVolumePercent;
    SReverbSettings reverb_;
    bool reverb_enabled_ = true;

    common::CVector3d cached_3d_listener_pos_;
    common::CVector3d cached_3d_listener_orient_front_;
    common::CVector3d cached_3d_listener_velocity_;
    std::array<common::CVector3d, CSfxSlot::kMaxChannels> virtual_speaker_positions_{};

    // Listed the first time they are asked about.
    std::vector<SSoundDeviceInfo> sound_devices_;
    int current_sound_device_ = -1;
    bool sound_device_active_ = false;
    bool sound_busy_flag_ = false;
    int audio_bits_per_sample_ = 16;
    int audio_channel_count_ = 2;
    int audio_sample_rate_ = 22050;
    // Only read and written back, so the INI keeps the shipped game's values.
    int hw_mixing_enabled_ = 1;
    float max_sw_latency_ = 0.5F;

    CSfxAnalyzer analyzer_;
};

} // namespace nocturne::sound
