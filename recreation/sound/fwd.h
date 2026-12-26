#pragma once

#include <cstdint>

namespace nocturne::sound {

class CReverb;
class CSampleInfo;
class CSfxAnalyzer;
class CSfxMixer;
class CSfxOptions;
class CSfxSample;
class CSfxSend;
class CSfxSlot;
class CSfxStream;
class CSfxVoice;
class CSndMain;
class ISfxPlayer;
enum class EPlaybackPosType : std::uint8_t;
struct SReverbSettings;
struct SSoundDeviceInfo;
struct SSoundMemoryStats;

} // namespace nocturne::sound
