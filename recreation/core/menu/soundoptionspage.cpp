#include "core/menu/soundoptionspage.h"

#include "core/frontend.h"
#include "core/menu/menu.h"
#include "core/sound/sound.h"
#include "shape/edittool/picklist.h"
#include "sound/sndmain/sfxoptions.h"
#include "sound/sndmain/sndmain.h"
#include "sound/sndmain/sounddeviceinfo.h"
#include "support/newmsg/newmsg.h"

#include <cmath>
#include <cstdint>
#include <format>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

enum class ESoundLine : std::uint8_t {
    Mute,
    Effects,
    Dialog,
    Music,
    Movie,
    Reverb,
    Rate,
    Quality,
    Type,
    Device,
};

// A level steps in fifths of its line's full scale.
constexpr float kVolumeStep = 0.2F;
constexpr float kNearSilent = 0.01F;
constexpr float kNearFull = 0.99F;
constexpr float kPastFull = 1.01F;
constexpr float kPercent = 100.0F;
// So a level a hair under a whole percent shows as it.
constexpr float kPercentRounding = 0.001F;
// The rates the line offers; the lowest is the original's 11050, not 11025.
constexpr int kRateLow = 11050;
constexpr int kRateMid = 22050;
constexpr int kRateHigh = 44100;
constexpr int kHighBitDepth = 16;
constexpr int kLowBitDepth = 8;
constexpr int kStereo = 2;
constexpr int kMono = 1;

int getNextRate(int rate, EMenuStep step) {
    if (step == EMenuStep::Back) {
        if (rate == kRateMid) {
            return kRateLow;
        }
        return rate == kRateHigh ? kRateMid : kRateHigh;
    }
    if (rate < kRateMid) {
        return kRateMid;
    }
    return rate < kRateHigh ? kRateHigh : kRateLow;
}

void addLine(std::vector<SMenuLine> &lines, ESoundLine line, std::string text) {
    lines.push_back({.id = std::to_underlying(line), .text = std::move(text)});
}

} // namespace

constexpr CSoundOptionsPage::SChannel CSoundOptionsPage::kEffects{.index = CSound::kEffectsChannel,
                                                                  .scale = 0.25F,
                                                                  .on_label = "sound_effects",
                                                                  .off_label = "sound_effects_off"};
constexpr CSoundOptionsPage::SChannel CSoundOptionsPage::kDialog{.index = CSound::kDialogChannel,
                                                                 .scale = 1.0F,
                                                                 .on_label = "sound_dialog",
                                                                 .off_label = "sound_dialog_off"};
constexpr CSoundOptionsPage::SChannel CSoundOptionsPage::kMusic{.index = CSound::kMusicChannel,
                                                                .scale = 0.25F,
                                                                .on_label = "sound_music",
                                                                .off_label = "sound_music_off"};

CSoundOptionsPage::CSoundOptionsPage(CMenu &menu, const SMenuOwners &owners)
    : CMenuPage(menu), owners_(owners) {}

std::optional<std::string> CSoundOptionsPage::title() {
    return label("sound_title");
}

std::string_view CSoundOptionsPage::getLayoutId() const {
    return "sound";
}

// The Movie Vol and Reverb lines are the enhanced game's. The original also checked the current device against
// the count, which selectSoundDevice keeps it under.
void CSoundOptionsPage::build(std::vector<SMenuLine> &lines) {
    const sound::CSndMain &sound_main = owners_.sound_main;
    addLine(lines, ESoundLine::Mute,
            label("sound_mute") + label(sound_main.isSoundMuted() ? "sound_muted" : "sound_on"));
    addLine(lines, ESoundLine::Effects, getChannelText(kEffects));
    addLine(lines, ESoundLine::Dialog, getChannelText(kDialog));
    addLine(lines, ESoundLine::Music, getChannelText(kMusic));
    addLine(lines, ESoundLine::Movie, getMovieText());
    addLine(lines, ESoundLine::Reverb,
            label(sound_main.isReverbEnabled() ? "sound_reverb" : "sound_reverb_off"));
    addLine(lines, ESoundLine::Rate,
            std::format("{}{}{}", label("sound_rate"), sound_main.getAudioSampleRate(),
                        label("sound_rate_unit")));
    addLine(lines, ESoundLine::Quality,
            std::format("{}{}{}", label("sound_quality"), sound_main.getAudioBitDepth(),
                        label("sound_quality_unit")));
    addLine(lines, ESoundLine::Type,
            label(sound_main.getAudioChannelCount() == kStereo ? "sound_stereo" : "sound_mono"));
    const int device = sound_main.getCurrentSoundDevice();
    std::string device_name;
    if (device >= 0) {
        device_name = owners_.sound_main.getSoundDeviceInfo(device).device_name;
    }
    addLine(lines, ESoundLine::Device, label("sound_device") + device_name);
}

void CSoundOptionsPage::decorate() {
    getMenu().drawAudioSpectrum();
}

// The original also kept a card with 3D sound at 16-bit stereo 44100, leaving the output alone
// when that held the format, and listed its Hardware mixing line; there is no hardware mixing.
EMenuOutcome CSoundOptionsPage::choose(int id, EMenuStep step) {
    sound::CSndMain &sound_main = owners_.sound_main;
    switch (static_cast<ESoundLine>(id)) {
    case ESoundLine::Mute:
        sound_main.setSoundMuted(!sound_main.isSoundMuted());
        if (!sound_main.isSoundMuted()) {
            owners_.sound.configure();
        }
        break;
    case ESoundLine::Effects:
        stepChannel(kEffects, step);
        playEffectsSample();
        break;
    case ESoundLine::Dialog:
        stepChannel(kDialog, step);
        break;
    case ESoundLine::Music:
        stepChannel(kMusic, step);
        break;
    case ESoundLine::Movie:
        stepMovieVolume(step);
        break;
    case ESoundLine::Reverb:
        sound_main.enableReverb(!sound_main.isReverbEnabled());
        break;
    case ESoundLine::Rate:
        stepSampleRate(step);
        break;
    case ESoundLine::Quality:
        toggleBitDepth();
        break;
    case ESoundLine::Type:
        toggleChannelCount();
        break;
    default:
        pickDevice();
        break;
    }
    return EMenuOutcome::Stay;
}

std::string CSoundOptionsPage::label(std::string_view id) const {
    return getLabel(owners_.content, owners_.messages, id);
}

std::string CSoundOptionsPage::getChannelText(const SChannel &channel) const {
    const sound::CSndMain &sound_main = owners_.sound_main;
    if (!sound_main.isSfxChannelEnabled(channel.index)) {
        return label(channel.off_label);
    }
    const float level = sound_main.getSfxChannelVol(channel.index);
    return std::format("{}{}{}", label(channel.on_label),
                       std::lround((level * kPercent / channel.scale) + kPercentRounding),
                       label("sound_percent"));
}

// Off is a level of nothing, as a channel's line shows a channel switched off.
std::string CSoundOptionsPage::getMovieText() const {
    const float level = owners_.sound_main.getMovieVolume();
    if (level <= 0.0F) {
        return label("sound_movie_off");
    }
    return std::format("{}{}{}", label("sound_movie"), std::lround(level * kPercent),
                       label("sound_percent"));
}

// The music has to be started again to be heard once its channel is back on.
void CSoundOptionsPage::stepChannel(const SChannel &channel, EMenuStep step) {
    sound::CSndMain &sound_main = owners_.sound_main;
    float level = sound_main.getSfxChannelVol(channel.index) / channel.scale;
    if (!sound_main.isSfxChannelEnabled(channel.index)) {
        sound_main.enableSfxChannel(channel.index, true);
        if (channel.index == CSound::kMusicChannel) {
            owners_.sound.configure();
        }
        level = step == EMenuStep::Back ? 1.0F : kVolumeStep;
    } else if (step == EMenuStep::Back) {
        level -= kVolumeStep;
        if (level < kNearSilent) {
            level = 0.0F;
            sound_main.enableSfxChannel(channel.index, false);
        }
    } else {
        level += kVolumeStep;
        if (level > kPastFull) {
            level = 0.0F;
            sound_main.enableSfxChannel(channel.index, false);
        } else if (level > kNearFull) {
            level = 1.0F;
        }
    }
    sound_main.setSfxChannelVol(channel.index, level * channel.scale);
}

// The same fifths, with no channel to switch off.
void CSoundOptionsPage::stepMovieVolume(EMenuStep step) {
    sound::CSndMain &sound_main = owners_.sound_main;
    float level = sound_main.getMovieVolume();
    if (step == EMenuStep::Back) {
        if (level <= 0.0F) {
            level = 1.0F;
        } else if (level - kVolumeStep < kNearSilent) {
            level = 0.0F;
        } else {
            level -= kVolumeStep;
        }
    } else if (level + kVolumeStep > kPastFull) {
        level = 0.0F;
    } else {
        level += kVolumeStep;
        if (level > kNearFull) {
            level = 1.0F;
        }
    }
    sound_main.setMovieVolume(level);
}

// The device is let go before its format changes; configure opens it again.
void CSoundOptionsPage::stepSampleRate(EMenuStep step) {
    sound::CSndMain &sound_main = owners_.sound_main;
    const int rate = getNextRate(sound_main.getAudioSampleRate(), step);
    sound_main.resetSoundDevice();
    sound_main.setAudioSampleRate(rate);
    owners_.sound.configure();
}

void CSoundOptionsPage::toggleBitDepth() {
    sound::CSndMain &sound_main = owners_.sound_main;
    sound_main.resetSoundDevice();
    sound_main.setAudioBitDepth(sound_main.getAudioBitDepth() == kHighBitDepth ? kLowBitDepth
                                                                               : kHighBitDepth);
    owners_.sound.configure();
}

void CSoundOptionsPage::toggleChannelCount() {
    sound::CSndMain &sound_main = owners_.sound_main;
    sound_main.resetSoundDevice();
    sound_main.setAudioChannelCount(sound_main.getAudioChannelCount() == kMono ? kStereo : kMono);
    owners_.sound.configure();
}

void CSoundOptionsPage::pickDevice() {
    sound::CSndMain &sound_main = owners_.sound_main;
    shape::CPickList list(owners_.pick_list);
    for (int device = 0; device < sound_main.getSoundDeviceCount(); ++device) {
        list.add(sound_main.getSoundDeviceInfo(device).device_name);
    }
    const int chosen = list.displayChoicesAndWaitForInput(label("sound_select_device"),
                                                          sound_main.getCurrentSoundDevice());
    if (chosen < 0) {
        return;
    }
    sound_main.closeSoundDevice();
    sound_main.selectSoundDevice(chosen);
    sound_main.initializeSoundDevice();
    owners_.sound.configure();
}

// A shot at the new level.
void CSoundOptionsPage::playEffectsSample() {
    sound::CSndMain &sound_main = owners_.sound_main;
    sound_main.pushSfxOptions();
    sound_main.setNextSfxFlags(sound::kSfxNonPositional);
    static_cast<void>(sound_main.startSfx(getMenu().getMenuLayout().effects_sample));
    sound_main.popSfxOptions();
}

} // namespace nocturne::core
