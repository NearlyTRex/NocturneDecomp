#!/usr/bin/env python3
"""Scaffold the pass-1 public API of the source recreation.

Reads the `recreation` export of nocedit.exe and the verified sibling mapping,
and writes into recreation/:

  <module>/fwd.h                         forward declarations and opaque enums
  <module>/<tu>/<class>.h                one header per class, public API only
  <module>/<tu>/<tu>.h                   the TU's public free functions
  tests/<module>/<tu>/<header>_test.cpp  interface tests for each header

Scope is game code: a function is included when its TU exists in nocturne.exe
and the function itself is paired with a nocturne.exe function. A method is
public when something outside its class calls it, takes its address, or
dispatches it through a vtable; a free function when something outside its TU
does.

Existing files are never overwritten unless --force is given, and platform/ is
never written at all. Originals that stay outside game code are listed in
PLATFORM_BOUNDARY with where their job went. Everything else the scaffold could
not express (unmapped OS types, slot-name disagreements, foreign vtable slots)
is printed as a report: a Ghidra correction, or a new PLATFORM_BOUNDARY entry.

Run from anywhere:
    python3 scripts/Python/scaffold_recreation.py --report-only
    python3 scripts/Python/scaffold_recreation.py
"""

import argparse
import collections
import glob
import json
import os
import re
import shutil
import subprocess
import sys

import command_line

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
ANNOTATIONS = os.path.join(ROOT, "annotations")
OUTPUT = os.path.join(ROOT, "recreation")

SKIPPED_MODULES = {"crt", "globals", "entry"}

# Lowest first. A module may name types from modules before it, never after.
MODULE_LAYERS = ["common", "platform", "engine", "sound", "support", "cockpit", "shape", "core", "wincore"]

# platform/ is hand-written: interfaces over the OS, implemented by the
# adapters in platform/sdl/. The scaffold only homes the original types those
# interfaces name, and never writes into the module.
PLATFORM_MODULE = "platform"
PLATFORM_TYPES = {
    "SNetworkAddr": "platform/udpsocket.cpp",
    "CExternalRendererBridge": "platform/renderer.cpp",
    "SInputFace": "platform/renderer.cpp",
    "SMRGLPrimitiveQuad": "platform/renderer.cpp",
    "SMRGLTextureBasic": "platform/renderer.cpp",
    "SRenderVertex": "platform/renderer.cpp",
    # The members of the types above, which platform holds by value.
    "SClipPlane": "platform/renderer.cpp",
    "SMRGLHeaderBasic": "platform/renderer.cpp",
    "SMRGLHeaderPrimitive": "platform/renderer.cpp",
    "SMRGLVertex": "platform/renderer.cpp",
    "SProjectedVertex": "platform/renderer.cpp",
    "STrianglePackedIndices": "platform/renderer.cpp",
}

# In-scope originals that are not recreated as game code, keyed by TU, class,
# "tu:function" or "tu:Class::method", with where each job goes: an OS adapter,
# a third-party library for a standard format, or the standard library.
PLATFORM_BOUNDARY = {
    "sound/snddx.cpp": "platform::IAudioDevice; miniaudio mixes in software",
    "sound/sndwav.cpp": "platform::IAudioDevice; miniaudio mixes in software",
    "sound/mp3.cpp": "miniaudio's decoder, which reads MP3",
    # The winmm poll is the shipped gamepad path; the enhanced one reads platform::IGamepad
    # and CGame::resetKeyState never reaches these.
    "wincore/winrun.cpp:initJoystick": "platform::IGamepad",
    "wincore/winrun.cpp:getJoystickState": "platform::IGamepad",
    # sndmain keeps its game API, sample loading and 3D math; miniaudio does the mixing,
    # resampling and streaming, pulled by platform::IAudioDevice, so there is no
    # pre-mixed queue to delay a new sound.
    "sound/sndmain.cpp:allocateHwSample": "dropped: no hardware mixing",
    "sound/sndmain.cpp:CSfxSample::allocateHwSample": "dropped: no hardware mixing",
    "sound/sndmain.cpp:CSfxSample::releaseBufferId": "dropped: no hardware mixing",
    "sound/sndmain.cpp:enableHwSoundMixing": "dropped: no hardware mixing",
    "sound/sndmain.cpp:isHardwareMixingEnabled": "dropped: no hardware mixing",
    "sound/sndmain.cpp:hasHardware3DSound": "dropped: no hardware mixing",
    "sound/sndmain.cpp:allocMixBuffers": "miniaudio mixing",
    "sound/sndmain.cpp:freeMixBuffers": "miniaudio mixing",
    "sound/sndmain.cpp:nextMixingBuffer": "miniaudio mixing",
    "sound/sndmain.cpp:getMixBufferCount": "miniaudio mixing",
    "sound/sndmain.cpp:convertMixBufToOutput": "miniaudio mixing",
    "sound/sndmain.cpp:generateSilence": "miniaudio mixing",
    "sound/sndmain.cpp:convertDoubleToFixed": "miniaudio mixing",
    "sound/sndmain.cpp:mixResampleMonoToStereo": "miniaudio resampling",
    "sound/sndmain.cpp:mixResampleStereoToStereo": "miniaudio resampling",
    "sound/sndmain.cpp:pollAndMixSfx": "miniaudio mixing",
    "sound/sndmain.cpp:CSfxSlot::mix": "miniaudio mixing; compute() sets each voice's gain, pan and pitch",
    "sound/sndmain.cpp:CSfxSlot::computeChannelDelays": "dropped: panning comes from the per-ear gains",
    "sound/sndmain.cpp:CSfxSlot::autoCalcDelayRemaining":
        "dropped: only the delays the game asks for are waited out, not a sound's travel time",
    # Nothing in either build calls these, or reads what they set.
    "sound/sndmain.cpp:computeComplexFFT": "dropped: no callers",
    "sound/sndmain.cpp:computeFFT": "dropped: no callers",
    "sound/sndmain.cpp:getChannelLevels": "dropped: no callers",
    "sound/sndmain.cpp:CSfxSample::computeDataSize": "dropped: no callers",
    "sound/sndmain.cpp:formatActiveSounds": "dropped: no callers",
    "sound/sndmain.cpp:formatSfxOptionsToString": "dropped: no callers",
    "sound/sndmain.cpp:freeSampleByName": "dropped: no callers",
    "sound/sndmain.cpp:killSfxByName": "dropped: only freeSampleByName called it",
    "sound/sndmain.cpp:getActiveSfxCount": "dropped: no callers",
    "sound/sndmain.cpp:getSfxOptions": "dropped: no callers",
    "sound/sndmain.cpp:isSampleLoaded": "dropped: no callers",
    "sound/sndmain.cpp:resetCurrentSfxOptions": "dropped: no callers",
    "sound/sndmain.cpp:setMemoryBudget": "dropped: no callers",
    "sound/sndmain.cpp:setNextSfxStaticVelocity": "dropped: no callers",
    "sound/sndmain.cpp:setNextSfxTrackedVelocity2": "dropped: no callers",
    "sound/sndmain.cpp:setSfxVelocity": "dropped: no callers",
    "sound/sndmain.cpp:setSfxTrackedDoublePosition": "dropped: no callers",
    "sound/sndmain.cpp:setSfxTrackedDoubleVelocity": "dropped: no callers",
    "sound/sndmain.cpp:setSfxUserData": "dropped: no callers",
    "sound/sndmain.cpp:setSfxIsActive": "dropped: no callers; it switched on compute()'s console trace",
    "sound/sndmain.cpp:clearNextSfxFlagBits": "dropped: only editor code called it",
    "sound/sndmain.cpp:setNextSfxTrackedDoublePosition": "dropped: only editor code called it",
    "sound/sndmain.cpp:setNextSfxUserData": "dropped: nothing read the user data",
    "sound/sndmain.cpp:set3DListenerOrientRight": "dropped: only the DirectSound device read it",
    "sound/sndmain.cpp:set3DListenerDistanceFactor": "dropped: its only caller passes 1.0, distances stay in feet",
    "sound/sndmain.cpp:isStreamableFile": "miniaudio streaming",
    "sound/sndmain.cpp:loadStreamingSoundFile": "miniaudio streaming",
    "sound/sndmain.cpp:pollAllStreams": "miniaudio streaming",
    "sound/sndmain.cpp:CSfxSample::getStreamingBufferSizeBytes": "miniaudio streaming",
    "sound/sndmain.cpp:CSfxSample::lock": "miniaudio streaming",
    "sound/sndmain.cpp:CSfxSample::releaseSoundBuffer": "miniaudio streaming",
    "sound/sndmain.cpp:CSfxSample::seek": "miniaudio streaming",
    "sound/sndmain.cpp:CSfxSample::pollStream": "miniaudio streaming",
    "sound/sndmain.cpp:audioThreadProc": "platform::IAudioDevice pulls on its own thread",
    "sound/sndmain.cpp:startSoundThread": "platform::IAudioDevice pulls on its own thread",
    "sound/sndmain.cpp:killSoundThread": "platform::IAudioDevice pulls on its own thread",
    "sound/sndmain.cpp:processAudio": "platform::IAudioDevice pulls on its own thread",
    "sound/sndmain.cpp:lockSound": "dropped: slots are touched only on the game thread",
    "sound/sndmain.cpp:unlockSound": "dropped: slots are touched only on the game thread",
    "sound/sndmain.cpp:getMaxSwLatency": "dropped: mixing happens as the device pulls",
    "sound/sndmain.cpp:setMaxSwSoundLatency": "dropped: mixing happens as the device pulls",
    "shape/memdbg.cpp": "std::make_unique and containers; the sanitizers cover what it tracked",
    "CExternalRenderer": "platform::IRenderer adapter; there is no renderer DLL to validate",
    "engine/special.cpp:bindRequiredDllFunction": "platform::IRenderer adapter; no renderer DLL",
    "engine/special.cpp:bindDllFunction": "platform::IRenderer adapter; no renderer DLL",
    "engine/special.cpp:initializeExternalRenderer": "platform::IRenderer adapter; no renderer DLL",
    "engine/special.cpp:shutdownExternalRenderer": "platform::IRenderer adapter; no renderer DLL",
    "engine/special.cpp:switchRenderer": "platform::IRenderer adapter; no renderer DLL",
    "engine/special.cpp:getCurrentRenderer": "platform::IRenderer adapter; no renderer DLL",
    # The decomp's .keep fixes the CPU as an Intel P6 with MMX, so the enhanced game always
    # takes the MMX and P6 paths and never quits for want of MMX.
    "core/mmx.c": "dropped: the MMX and P6 paths are always taken",
    "engine/2d.c:buildBlendTables": "dropped: its two blend tables have no reader",
    "engine/font.cpp:CBitFont::render3DCharacter": "dropped: nothing sets use_3d_rendering",
    "engine/font.cpp:setShadowColor": "dropped: no callers; the shadow colour stays black",
    "engine/3d.c:initTextureCache":"engine::initTextureCache in texture.cpp; this is a JMP thunk to it",
    "engine/3d.c:freeTextureCache": "engine::freeTextureCache in texture.cpp; this is a JMP thunk to it",
    "support/trisock.cpp:startupWinsock": "platform::INetwork adapter lifetime",
    "support/trisock.cpp:cleanupWinsock": "platform::INetwork adapter lifetime",
    "support/trisock.cpp:getIPAddress": "platform::IUdpSocket adapter (SOCKADDR_IN conversion)",
    "support/trisock.cpp:buildSockaddrIn": "platform::IUdpSocket adapter (SOCKADDR_IN conversion)",
    "support/trisock.cpp:copyIPAddress": "platform::IUdpSocket adapter (SOCKADDR_IN conversion)",
    "support/trisock.cpp:convertSockAddr": "platform::IUdpSocket adapter (SOCKADDR_IN conversion)",
    "wincore/wddvmem.cpp:reinitializeDirectDraw": "platform::IDisplay adapter",
    "wincore/wddvmem.cpp:shutdownDirectDraw": "platform::IDisplay adapter",
    "wincore/wddvmem.cpp:restoreVideoAndMinimizeWindow": "platform::IDisplay adapter",
    "wincore/wddvmem.cpp:videoRestore": "platform::IDisplay adapter (surface-lost recovery)",
    "wincore/wddvmem.cpp:stubFunction": "dropped: empty body",
    "wincore/wddvmem.cpp:loadLibrary": "dropped: no renderer DLL",
    "wincore/wddvmem.cpp:getProcAddress": "dropped: no renderer DLL",
    "wincore/wddvmem.cpp:freeLibrary": "dropped: no renderer DLL",
    "wincore/winvideo.cpp:openMovie": "platform::IMoviePlayer::openMovie",
    "wincore/winvideo.cpp:closeMovie": "platform::IMoviePlayer::closeMovie",
    "wincore/winvideo.cpp:toggleMoviePlayback": "platform::IMoviePlayer::setMoviePlayback",
    "wincore/winvideo.cpp:positionMovieWindow": "platform::IMoviePlayer adapter",
    "wincore/winrun.cpp:winMain": "main.cpp",
    "wincore/winrun.cpp:mainWindowProc": "kept; declared with its first body, taking platform::SWindowEvent",
    "wincore/winrun.cpp:calibrateCPUSpeed": "platform::IClock adapter; the calibrated speed is never read",
    "wincore/winrun.cpp:endPeriod": "platform::IClock adapter",
    "wincore/winrun.cpp:sleep": "platform::IClock::sleep",
    "wincore/winrun.cpp:createMutex": "std::timed_mutex",
    "wincore/winrun.cpp:waitForMutex": "std::timed_mutex",
    "wincore/winrun.cpp:waitForMutexTimeout": "std::timed_mutex",
    "wincore/winrun.cpp:releaseMutex": "std::timed_mutex",
    "wincore/winrun.cpp:createThread": "std::thread",
    "wincore/winrun.cpp:setThreadPriority": "dropped: audio is mixed on the adapter's callback thread",
    "wincore/winrun.cpp:getRegistryStringValue": "dropped: only reads the Matrox setting below",
    "wincore/winrun.cpp:setRegistryStringValue": "dropped: only writes a Matrox driver setting",
    "wincore/winrun.cpp:doNothing2": "dropped: empty body",
    # Retail reads only version 4 geometry; converting older .GEO files was the editor's, and
    # these served only that.
    "core/dtrace.cpp:CDemonRaytrace::allocCubeList": "dropped: old geometry only",
    "core/dtrace.cpp:CDemonRaytrace::freeCubeList": "dropped: old geometry only",
    "core/dtrace.cpp:CDemonRaytrace::allocTriList": "dropped: old geometry only",
    "core/dtrace.cpp:CDemonRaytrace::freeTriList": "dropped: old geometry only",
    "core/dtrace.cpp:CDemonRaytrace::consolidateTriList": "dropped: old geometry only",
    "core/dtrace.cpp:CDemonRaytrace::convertCubeIndexToPosition": "dropped: old geometry only",
    "core/dtri.cpp:CDemonTriangle::readDataBinary": "dropped: old geometry only",
    "core/dpart.cpp:CDemonPart::ctor": "dropped: old geometry only",
    "core/dpart.cpp:CDemonPart::free": "dropped: old geometry only",
    "core/dpart.cpp:CDemonPart::dtor": "dropped: old geometry only",
}

# 3d.c's MRGL interpreter: its polygon ops and helpers run only from its own handler table,
# whose one reader, dispatchMRGLBlockChain, is reached from nothing outside the interpreter in
# nocedit, retail or BW1-3, and the rest of its callers are editor code. The game draws its
# models, geometry, cloth and water through CDemonRenderer instead.
MRGL_INTERPRETER = (
    "abortOldFuncNoOpcode", "badMRGLStruct", "transformAndBufferVertices", "lookupLitColor",
    "calculatePolygonLighting", "processVertexLighting", "processTextureCoordinates",
    "renderPolygonGrayscaleLitOp5", "renderPolygonFogColorOp6", "renderPolygonTexturedLitOp7",
    "renderPolygonFogTexturedWrappedOp8", "abortOldFuncOp9", "processPolygonColor",
    "abortOldFuncOp11", "abortOldFuncOp12", "renderPolygonTexturedNormalizedUVLitOp14",
    "renderPolygonTexturedUVLitPlaneMasked", "renderPolygonSolidTexturedOp15", "abortOldFuncOp16",
    "renderPolygonSolidLitClampedOp17", "abortOldFuncOp18", "setRelativeCoord",
    "renderPolygonTexturedNormalizedOp21", "setActiveRenderColor", "drawLineStrip2D",
    "clipAndDrawLine3D", "drawLineStrip3D", "abortOldFuncOp23",
    "renderPolygonLitAlphaPlaneMaskedUVOp24", "renderPolygonAdaptivePlaneMaskedUVOp34",
    "renderPolygonLitNearPlaneOp35", "renderPolygonAdaptiveDepthOp25",
    "renderPolygonLitAlphaPlaneMaskedOp26", "renderPolygonFogColorDepthOp27", "abortOldFuncOp28",
    "updateAnimatedTexture", "renderPolygonTexturedUVLitOp30", "setVertexTextureU",
    "renderPolygonDestReadBlendOp33", "renderPolygonTexturedUVLit",
    "renderPolygonTexturedNormalizedUVLit2", "renderPolygonAlphaTexturedNormalizedLit",
    "renderPolygonTexturedNormalizedUVLit", "renderPolygonAlphaBlendedPlaneMaskedOp36",
    "renderPolygonAlphaBlendedPlaneMaskedPerspOp37", "renderPolygonFogTexturedPerspOp39",
    "renderPolygonDepthWritePass", "renderPolygonTexturedHardwareOp40",
    "renderPolygonSolidTexturedHardwareOp53", "renderPolygonFogTexturedPlaneMaskedOp41",
    "renderPolygonFogTexturedDepthOp42", "renderPolygonTexturedDepthWriteOp43",
    "renderPolygonFogTexturedDepthWriteOp44", "renderPolygonTexturedOp45",
    "renderPolygonTexturedOp46", "renderPolygonTexturedDepthWriteOp47",
    "renderPolygonSolidTexturedLitOp48", "renderPolygonTexturedDepthLitOp49",
    "renderPolygonTexturedNormalizedOp50", "renderPolygonSolidTexturedClampedOp51",
    "renderPolygonAdaptiveFogTexturedOp52", "renderPolygonGrayscaleLitOp54",
    "renderPolygonDestReadBlendDepthLitOp55", "renderPolygonLitAlphaPlaneMaskedUVOp56",
    "renderPolygonSolidLitOp62", "renderPolygonFullEffectsLitOp57",
    "renderPolygonVertexAlphaLitOp60", "renderPolygonBlendedLitOp63", "setRenderAlphaFromBlock",
    "renderPolygonAlphaBlendedDepthWritePlaneMaskedOp58",
    "renderPolygonAlphaBlendedDepthWritePerspOp59", "renderPolygonFullEffectsBufferedOp65",
    "renderPolygonFullEffectsDirectOp66", "renderPolygonWithRenderFlags",
    "renderPolygonWithRenderFlagsUV", "dispatchMRGLBlockChain", "flushRenderQueue",
    "dispatchMRGLToRenderer", "drawLine3DFromIndices",
)
PLATFORM_BOUNDARY.update({"engine/3d.c:%s" % method: "dropped: only the MRGL interpreter runs it"
                          for method in MRGL_INTERPRETER})
PLATFORM_BOUNDARY["engine/keyframe.c:interpolateCubicKeyframes"] = (
    "dropped: only the MRGL interpreter runs it")

# Types written by hand in a generated module, each with its forward declaration ({} is
# the name), declared in its fwd.h with the rest, and the directories holding them, which
# --prune leaves alone.
HAND_WRITTEN_CLASSES = {"common": {
    "CBinaryReader": "class {};",
    "CBinaryWriter": "class {};",
    "CFrameConverter": "class {};",
    "CMovieClock": "class {};",
    "CPolygonBatch": "class {};",
    "CTextScanner": "class {};",
    "EBlendFactor": "enum class {} : std::uint8_t;",
    "EDepthFunction": "enum class {} : std::uint8_t;",
    "EMipFilter": "enum class {} : std::uint8_t;",
    "ETextureFilter": "enum class {} : std::uint8_t;",
    "SLighting": "struct {};",
    "SPipelineState": "struct {};",
    "SRenderStateInput": "struct {};",
    "SScreenVertex": "struct {};",
    "SVertexContext": "struct {};",
    "SVertexInput": "struct {};",
    "SMovieProgress": "struct {};",
    "EPixelLayout": "enum class {} : std::uint8_t;",
    "SExtent": "struct {};",
    "SFrameUpload": "struct {};",
    "SPixelFormat": "struct {};",
    "SPoint": "struct {};",
    "SPresentation": "struct {};",
    "SViewport": "struct {};",
    "SWildcardPath": "struct {};",
}}
HAND_WRITTEN_DIRS = {"common/error", "common/input", "common/math", "common/net", "common/render",
                     "common/serial", "common/text", "common/video", "tests/common/error",
                     "tests/common/input", "tests/common/math", "tests/common/net",
                     "tests/common/render", "tests/common/serial", "tests/common/text",
                     "tests/common/video"}

# Parameters naming an OS handle the adapter owns; the kept function loses them.
DROPPED_PARAMS = {"engine/special.cpp:loadExternalRenderer": {"window_handle"}}
MATH_TYPE = re.compile(r"^(C(Vector|Matrix|Quaternion)\d\w*|UOrientationVector)$")
MATH_HOME = "common/math.cpp"
ARTIFACT_METHOD = re.compile(r"^arr(c|d)tor\d*$")
SPECIAL_METHOD = re.compile(r"^(ctor|dtor|copy)\d*$")

BUILTIN_TYPES = {
    "void": ("void", None), "bool": ("bool", None), "char": ("char", None),
    "float": ("float", None), "double": ("double", None), "int": ("int", None),
    "short": ("std::int16_t", "<cstdint>"), "long": ("std::int32_t", "<cstdint>"),
    "longlong": ("std::int64_t", "<cstdint>"), "sbyte": ("std::int8_t", "<cstdint>"),
    "schar": ("std::int8_t", "<cstdint>"),
    "uint": ("std::uint32_t", "<cstdint>"), "ulong": ("std::uint32_t", "<cstdint>"),
    "dword": ("std::uint32_t", "<cstdint>"), "ushort": ("std::uint16_t", "<cstdint>"),
    "word": ("std::uint16_t", "<cstdint>"), "uchar": ("std::uint8_t", "<cstdint>"),
    "byte": ("std::uint8_t", "<cstdint>"), "ulonglong": ("std::uint64_t", "<cstdint>"),
    "qword": ("std::uint64_t", "<cstdint>"),
    "int8_t": ("std::int8_t", "<cstdint>"), "int16_t": ("std::int16_t", "<cstdint>"),
    "int32_t": ("std::int32_t", "<cstdint>"), "int64_t": ("std::int64_t", "<cstdint>"),
    "uint8_t": ("std::uint8_t", "<cstdint>"), "uint16_t": ("std::uint16_t", "<cstdint>"),
    "uint32_t": ("std::uint32_t", "<cstdint>"), "uint64_t": ("std::uint64_t", "<cstdint>"),
}

# Platform-header types with a portable standard equivalent. Anything else
# from a System header is an OS handle or a Watcom internal and keeps its
# function out of pass 1.
SYSTEM_TYPES = {
    "_FILE": ("std::FILE", "<cstdio>"), "FILE": ("std::FILE", "<cstdio>"),
    "SIZE_T": ("std::size_t", "<cstddef>"), "size_t": ("std::size_t", "<cstddef>"),
    "_ostream": ("std::ostream", "<ostream>"), "_istream": ("std::istream", "<istream>"),
    "ifstream": ("std::ifstream", "<fstream>"), "streambuf": ("std::streambuf", "<streambuf>"),
    "ios": ("std::ios", "<ios>"), "filebuf": ("std::filebuf", "<fstream>"),
    "time_t": ("std::time_t", "<ctime>"), "_tm": ("std::tm", "<ctime>"),
    "va_list_t": ("std::va_list", "<cstdarg>"),
    "DWORD": ("std::uint32_t", "<cstdint>"), "UINT": ("std::uint32_t", "<cstdint>"),
    "BOOL": ("int", None), "LPVOID": ("void *", None),
    "LPSTR": ("char *", None), "LPCSTR": ("const char *", None),
}

CPP_KEYWORDS = set("""
alignas alignof and and_eq asm auto bitand bitor bool break case catch char char8_t
char16_t char32_t class compl concept const consteval constexpr constinit const_cast
continue co_await co_return co_yield decltype default delete do double dynamic_cast else
enum explicit export extern false float for friend goto if inline int long mutable
namespace new noexcept not not_eq nullptr operator or or_eq private protected public
register reinterpret_cast requires return short signed sizeof static static_assert
static_cast struct switch template this thread_local throw true try typedef typeid
typename union unsigned using virtual void volatile wchar_t while xor xor_eq
""".split())


class Unmappable(Exception):
    """A type with no portable spelling; its function stays out of pass 1."""


def load_buckets(program, part):
    items = []
    for path in sorted(glob.glob(os.path.join(ANNOTATIONS, program, "recreation", part,
                                              "%s_bucket_*.json" % part))):
        with open(path, encoding="utf-8") as f:
            items.extend(json.load(f))
    return items


def module_of(tu):
    return tu.split("/")[0]


def boundary_destination(f):
    cls = f.get("cls")
    qualified = "%s::%s" % (cls, f["method"]) if cls else f["method"]
    for key in (f["tu"], cls, "%s:%s" % (f["tu"], qualified)):
        if key and key in PLATFORM_BOUNDARY:
            return PLATFORM_BOUNDARY[key]
    return None


def module_layer(module):
    return MODULE_LAYERS.index(module) if module in MODULE_LAYERS else len(MODULE_LAYERS)


def tu_stem(tu):
    return os.path.splitext(os.path.basename(tu))[0]


def header_stem(name):
    """`CDemonActor` -> `demonactor`, `SDamageInfo` -> `damageinfo`."""
    return (name[1:] if re.match(r"^[CSUE][A-Z0-9]", name) else name).lower()


class Model:
    def __init__(self):
        self.types = {t["name"]: t for t in load_buckets("nocedit.exe", "types")}
        self.functions = {f["addr"]: f for f in load_buckets("nocedit.exe", "functions")}
        self.vtables = load_buckets("nocedit.exe", "vtables")
        self.descriptors = load_buckets("nocedit.exe", "descriptors")
        game_tus = {f["tu"] for f in load_buckets("nocturne.exe", "functions")}
        mapping_path = os.path.join(ANNOTATIONS, "nocturne.exe", "reports",
                                    "sibling_verified_mapping.json")
        with open(mapping_path, encoding="utf-8") as f:
            paired = {p["a"] for p in json.load(f)["pairs"]}

        self.report = collections.defaultdict(list)
        self.in_scope = {}
        self.replaced = {}
        for addr, f in self.functions.items():
            if module_of(f["tu"]) in SKIPPED_MODULES or f["tu"] not in game_tus:
                continue
            if addr not in paired:
                continue
            if ARTIFACT_METHOD.match(f["method"]) and f.get("cls"):
                continue
            cls = f.get("cls")
            if cls and self.types.get(cls, {}).get("kind") == "struct" and SPECIAL_METHOD.match(f["method"]):
                continue  # compiler-generated member-wise specials
            destination = boundary_destination(f)
            if destination:
                self.replaced[addr] = f
                self.report["not recreated as game code (not an error)"].append(
                    "%s -> %s" % (f["name"], destination))
                continue
            self.in_scope[addr] = f
        for f in self.in_scope.values():
            dropped = DROPPED_PARAMS.get("%s:%s" % (f["tu"], f["method"]))
            if dropped:
                f["params"] = [p for p in f.get("params", []) if p["name"] not in dropped]
        self.replaced_classes = {f["cls"] for f in self.replaced.values() if f.get("cls")}
        matched = set()
        for f in self.replaced.values():
            cls = f.get("cls")
            qualified = "%s::%s" % (cls, f["method"]) if cls else f["method"]
            matched.update({f["tu"], cls, "%s:%s" % (f["tu"], qualified)})
        for key in sorted(set(PLATFORM_BOUNDARY) - matched):
            self.report["platform boundary entry matches nothing in scope"].append(key)

        # Table entries are data references too; they are not address-taken uses.
        self.slot_addrs = set()
        for table in self.vtables:
            for slot in table["slots"]:
                self.slot_addrs.add("%08x" % (int(table["addr"], 16) + slot["offset"]))
        for table in self.descriptors:
            for i in range(3):
                self.slot_addrs.add("%08x" % (int(table["addr"], 16) + 4 * i))
        self.copy_ctors = {d["slots"]["copy"] for d in self.descriptors if "copy" in d["slots"]}

    def parent(self, name):
        return self.types.get(name, {}).get("parent")

    def ancestors(self, name):
        chain, p = [], self.parent(name)
        while p and p != name and p not in chain:
            chain.insert(0, p)
            p = self.parent(p)
        return chain

    def is_external_caller(self, caller_addr, f):
        caller = self.functions.get(caller_addr)
        if caller is None:
            return False
        if module_of(caller["tu"]) not in SKIPPED_MODULES and caller_addr not in self.in_scope:
            return False
        if f.get("cls"):
            return caller.get("cls") != f["cls"]
        return caller["tu"] != f["tu"]

    def is_public(self, f):
        # A TU's static initializer is only the CRT's to call. Its logic goes to the constructor
        # or owner that covers it, which takes its address line, so it is never declared.
        if f["method"] == "staticInit" and not f.get("cls"):
            return False
        if any(self.is_external_caller(c, f) for c in f.get("callers", [])):
            return True
        return any(ref not in self.slot_addrs for ref in f.get("data_refs", []))


class Declarations:
    """Collects what one header needs while rendering its signatures."""

    def __init__(self, scaffold, module):
        self.scaffold = scaffold
        self.module = module
        self.system_includes = set()
        self.fwd_modules = set()
        self.headers = set()

    def qualify(self, name):
        home = self.scaffold.type_home.get(name)
        if home is None:
            raise Unmappable("%s has no home" % name)
        module = module_of(home)
        self.fwd_modules.add(module)
        return name if module == self.module else "%s::%s" % (module, name)

    def type_ref(self, ref, extra_ptr=0):
        ptr = ref.get("ptr", 0) + len(ref.get("array", [])) + extra_ptr
        kind, name = ref.get("kind"), ref["name"]
        if kind == "builtin":
            if name not in BUILTIN_TYPES:
                raise Unmappable("builtin %s" % name)
            spelled, include = BUILTIN_TYPES[name]
        elif kind == "system" and name in BUILTIN_TYPES:
            spelled, include = BUILTIN_TYPES[name]
        elif kind == "system":
            if name not in SYSTEM_TYPES:
                raise Unmappable("platform type %s (%s.h)" % (name, ref.get("header", "?")))
            spelled, include = SYSTEM_TYPES[name]
        elif kind == "typedef":
            target = self.scaffold.model.types.get(name, {}).get("target")
            if not target:
                raise Unmappable("typedef %s" % name)
            return self.type_ref(target, ptr)
        elif kind in ("class", "struct", "union", "enum"):
            # A declaration needs only the forward declaration, even by value.
            spelled, include = self.qualify(name), None
        elif kind == "funcdef":
            alias = self.scaffold.funcdef_alias.get(name)
            if alias is None:
                raise Unmappable("funcdef %s" % name)
            spelled, include = alias[0], None
            self.headers.add(alias[1])
        else:
            raise Unmappable("%s type %s" % (kind, name))
        if include:
            self.system_includes.add(include)
        if ptr and spelled.endswith("*"):
            return spelled + "*" * ptr
        return spelled + (" " + "*" * ptr if ptr else "")

    def parameters(self, params, variadic):
        used, out = set(), []
        for p in params:
            name = p["name"]
            if name in CPP_KEYWORDS:
                name += "_"
            while name in used:
                name += "_"
            used.add(name)
            spelled = self.type_ref(p["type"])
            out.append(spelled + name if spelled.endswith("*") else "%s %s" % (spelled, name))
        if variadic:
            out.append("...")
        return out

    def types_only(self, params):
        return [self.type_ref(p["type"]) for p in params]

    def signature(self, f):
        """(ret, params, types) for `f`, all or nothing: a function left out as
        unmappable leaves no include or forward declaration behind."""
        saved = set(self.system_includes), set(self.fwd_modules), set(self.headers)
        try:
            ret = self.type_ref(f["ret"])
            params = self.parameters(f.get("params", []), f.get("variadic"))
            types = self.types_only(f.get("params", [])) + (["..."] if f.get("variadic") else [])
        except Unmappable:
            self.system_includes, self.fwd_modules, self.headers = saved
            raise
        return ret, params, types


def void_pointer_count(f):
    return sum(1 for p in f.get("params", [])
               if p["type"]["name"] == "void" and p["type"].get("ptr", 0) > 0)


def is_trivial(f):
    """No calls and at most `MOV EAX,[ESP+4]; RET`: the body only returns `this`."""
    return not f.get("calls") and f.get("instructions", 3) <= 2


def is_copy_assignment(f):
    """An `assign` from its own class that calls nothing: a member-wise operator=."""
    params = f.get("params", [])
    return (re.match(r"^assign\d*$", f["method"]) is not None and not f.get("calls")
            and len(params) == 1 and params[0]["type"]["name"] == f.get("cls"))


def parameter_key(f):
    refs = [p["type"] for p in f.get("params", [])]
    return json.dumps(refs, sort_keys=True) + str(bool(f.get("variadic")))


def signature_key(f):
    return json.dumps(f["ret"], sort_keys=True) + parameter_key(f)


def pointer_join(spelled):
    return spelled if spelled.endswith("*") else spelled + " "


class Scaffold:
    def __init__(self, model):
        self.model = model
        self.report = model.report
        self.methods = collections.defaultdict(list)   # cls -> [function]
        self.free = collections.defaultdict(list)      # tu -> [function]
        for f in model.in_scope.values():
            if f.get("cls"):
                self.methods[f["cls"]].append(f)
            else:
                self.free[f["tu"]].append(f)
        self.vtable_of = self.primary_vtables()
        self.add_abstract_tables()
        self.classes = self.select_classes()
        self.type_home = self.assign_homes()
        self.header_files = self.assign_header_files()
        self.funcdef_alias = {}

    # -- vtables ----------------------------------------------------------

    def primary_vtables(self):
        tables = collections.defaultdict(list)
        for table in self.model.vtables:
            tables[table["owner"]].append(table)
        primary = {}
        for owner, owned in tables.items():
            owned.sort(key=lambda t: -len(t["slots"]))
            primary[owner] = owned[0]
            for extra in owned[1:]:
                self.report["secondary vtable ignored"].append(
                    "%s: %s (%d slots) besides %s" % (owner, extra["addr"], len(extra["slots"]), owned[0]["addr"]))
        return primary

    def add_abstract_tables(self):
        """Give a table-less base the slots all its derived tables share.

        Watcom emits no vtable for an abstract class that is never
        instantiated, so its virtuals are visible only in the derived tables.
        Two or more derived classes agreeing on a slot is the evidence that
        the base introduced it; destructor slots are left to the destructor.
        Only derived classes with in-scope methods count.
        """
        children = collections.defaultdict(list)
        for owner, table in self.vtable_of.items():
            parent = self.model.parent(owner)
            in_scope = self.methods.get(owner) or owner in self.model.replaced_classes
            if parent and parent not in self.vtable_of and in_scope:
                children[parent].append(table)
        for base, tables in sorted(children.items()):
            if len(tables) < 2:
                continue
            shared = None
            for table in tables:
                offsets = set()
                for slot in table["slots"]:
                    f = self.slot_method(slot)
                    if f is None or not re.match(r"^dtor\d*$", f["method"]):
                        offsets.add(slot["offset"])
                shared = offsets if shared is None else shared & offsets
            if shared:
                self.vtable_of[base] = {"addr": None, "owner": base, "synthetic": True,
                                        "slots": [{"addr": None, "offset": o, "pure": True} for o in sorted(shared)]}

    def slot_method(self, slot):
        return self.model.functions.get(slot["addr"])

    def introducer(self, cls, offset):
        """The highest class whose table holds `offset`; `cls` itself holds every offset asked about."""
        return next(c for c in self.model.ancestors(cls) + [cls]
                    if any(s["offset"] == offset for s in self.vtable_of.get(c, {}).get("slots", [])))

    def struct_slot_name(self, intro, offset):
        """The slot's field name in Ghidra's <intro>_vtable struct, if it has one.

        A class's struct covers only the slots it introduces, so its offsets
        start where the tables of the ancestors' structs end.
        """
        table = self.model.types.get(intro + "_vtable", {}).get("vtable_slots")
        if not table:
            return None
        start = sum(4 * len(self.model.types.get(a + "_vtable", {}).get("vtable_slots", []))
                    for a in self.model.ancestors(intro))
        return next((s["name"] for s in table if s["offset"] == offset - start), None)

    def plan_virtuals(self):
        """One name and one signature per (introducing class, slot).

        The name is the field name in Ghidra's vtable struct for the
        introducing class. Without one, every implementation votes once and
        names already used higher in the hierarchy are skipped, so two slots
        never collapse into one declaration. The signature is taken from an
        implementation bearing that name: the one with the fewest void *
        parameters, then the introducer's own. A body that fills several slots carries only one of their
        names, so it is not counted as a disagreement.

        A slot none of whose implementations is in scope belongs to the
        editor (retail's tables omit it) and is not declared.
        """
        votes = collections.defaultdict(collections.Counter)
        impls = collections.defaultdict(list)
        # Implementations replaced by platform adapters still name and type the
        # slots they fill.
        for owner in sorted(self.classes | self.model.replaced_classes):
            table = self.vtable_of.get(owner)
            if not table:
                continue
            filled = collections.Counter(s["addr"] for s in table["slots"])
            for slot in table["slots"]:
                f = self.slot_method(slot)
                if slot.get("pure") or f is None or re.match(r"^dtor\d*$", f["method"]):
                    continue
                if f.get("cls") != owner and not slot.get("foreign"):
                    continue
                key = (self.introducer(owner, slot["offset"]), slot["offset"])
                impls[key].append(f)
                if filled[slot["addr"]] == 1 and not slot.get("foreign"):
                    votes[key][f["method"]] += 1

        self.virtual_decl = {}
        self.virtual_impls = impls
        game = self.model.in_scope.keys() | self.model.replaced.keys()
        self.editor_slots = {key for key, fs in impls.items() if not any(f["addr"] in game for f in fs)}
        taken = collections.defaultdict(set)
        order = sorted(impls, key=lambda k: (len(self.model.ancestors(k[0])), k[0], k[1]))
        for key in order:
            if key in self.editor_slots:
                continue
            intro, offset = key
            struct_name = self.struct_slot_name(intro, offset)
            if struct_name:
                name = struct_name
                for method in sorted(votes[key]):
                    if method != name:
                        renamed = sorted(f["name"] for f in impls[key] if f["method"] == method)
                        self.report["slot implementation named differently from its vtable field (rename in Ghidra)"].append(
                            "%s+%d field %s: %s" % (intro, offset, name, ", ".join(renamed)))
            else:
                used = set(taken[intro])
                for a in self.model.ancestors(intro):
                    used |= taken[a]
                ranked = [n for n, _ in votes[key].most_common()] or [f["method"] for f in impls[key]]
                name = next((n for n in ranked if n not in used), None)
                if len(votes[key]) > 1 or name != ranked[0]:
                    self.report["virtual slot named inconsistently, no vtable struct (rename in Ghidra)"].append(
                        "%s+%d: %s -> %s" % (intro, offset,
                                             ", ".join("%s x%d" % kv for kv in votes[key].most_common()), name))
            if name is None:
                continue
            taken[intro].add(name)
            # A body shared by several slots carries one slot's prototype, so the
            # signature comes from an implementation that bears the slot's name.
            # Ghidra types some parameters void * where the decompiled output reads
            # better that way; the most specific prototype wins, then the introducer's.
            named = [f for f in impls[key] if f["method"] == name] or impls[key]
            source = min(named, key=lambda f: (void_pointer_count(f), f["cls"] != intro))
            self.virtual_decl[key] = (name, source)

    def virtuals_above(self, cls):
        """Base virtual name -> parameter keys, for the classes above `cls`."""
        above = collections.defaultdict(set)
        for (intro, _), (name, source) in self.virtual_decl.items():
            if intro in self.model.ancestors(cls):
                above[name].add(parameter_key(source))
        return above

    # -- classes and homes ------------------------------------------------

    def select_classes(self):
        classes = set(self.methods)
        for owner in self.vtable_of:
            if owner in classes or any(c in classes for c in self.descendants(owner)):
                classes.add(owner)
        for cls in list(classes):
            classes.update(self.model.ancestors(cls))
        return {c for c in classes if self.model.types.get(c, {}).get("kind") in ("class", "struct")}

    def descendants(self, cls):
        return [c for c in self.model.types if cls in self.model.ancestors(c)]

    def assign_homes(self):
        """Home TU per type, keeping module dependencies one-way.

        Math value types go to common/math: their only bodies are inline
        copies scattered across core. A class with methods lives in the TU
        holding most of them. Any other type lives in the lowest-layer module
        whose signatures use it, so a lower module never names a higher one.
        """
        homes = {name: MATH_HOME for name in self.model.types if MATH_TYPE.match(name)}
        for name, home in PLATFORM_TYPES.items():
            if name in self.model.types:
                homes[name] = home
            else:
                self.report["platform type missing from the export (renamed in Ghidra?)"].append(name)
        for cls in self.classes:
            if cls in homes:
                continue
            counts = collections.Counter(f["tu"] for f in self.methods.get(cls, []))
            rtti = self.model.types[cls].get("rtti_file")
            if counts:
                ctor_tus = {f["tu"] for f in self.methods[cls] if f["method"].startswith("ctor")}
                homes[cls] = max(sorted(counts), key=lambda tu: (counts[tu], tu in ctor_tus))
            elif rtti and rtti in {f["tu"] for f in self.model.in_scope.values()}:
                homes[cls] = rtti
        usage = collections.defaultdict(collections.Counter)
        for f in self.model.in_scope.values():
            for ref in [f["ret"]] + [p["type"] for p in f.get("params", [])]:
                usage[ref["name"]][f["tu"]] += 1
        for name, t in self.model.types.items():
            if name in homes or t["kind"] not in ("class", "struct", "union", "enum", "funcdef"):
                continue
            if usage.get(name):
                lowest = min({module_of(tu) for tu in usage[name]}, key=module_layer)
                tus = [tu for tu in sorted(usage[name]) if module_of(tu) == lowest]
                homes[name] = max(tus, key=lambda tu: usage[name][tu])
        for name in [n for n, home in homes.items() if home == MATH_HOME]:
            if name not in self.classes and name not in usage:
                del homes[name]
        for cls in self.classes:
            if cls not in homes:
                fallback = next((homes[d] for d in self.descendants(cls) if d in homes), None)
                if fallback:
                    homes[cls] = fallback
                else:
                    self.report["class without a home TU"].append(cls)
        return homes

    def assign_header_files(self):
        files = {}
        by_dir = collections.defaultdict(list)
        for cls in sorted(self.classes):
            if cls in self.type_home:
                by_dir[os.path.splitext(self.type_home[cls])[0]].append(cls)
        for directory, classes in by_dir.items():
            stems = collections.Counter(header_stem(c) for c in classes)
            for cls in classes:
                stem = header_stem(cls) if stems[header_stem(cls)] == 1 else cls.lower()
                files[cls] = os.path.join(directory, stem + ".h")
        return files

    def tu_header(self, tu):
        directory = os.path.splitext(tu)[0]
        stem = tu_stem(tu)
        taken = {os.path.basename(p) for c, p in self.header_files.items()
                 if os.path.dirname(p) == directory}
        name = stem + ".h" if stem + ".h" not in taken else stem + "_functions.h"
        return os.path.join(directory, name)

    # -- rendering --------------------------------------------------------

    def render(self, emit, root=OUTPUT):
        self.plan_virtuals()
        self.plan_funcdefs()
        polymorphic = {c for c in self.classes
                       if c in self.vtable_of or any(a in self.vtable_of for a in self.model.ancestors(c))}
        for cls in sorted(self.classes):
            if cls in self.header_files:
                self.render_class(cls, polymorphic, emit)
        for tu in sorted(self.free):
            self.render_tu(tu, emit)
        self.render_fwd(emit, root)

    def plan_funcdefs(self):
        for name, t in self.model.types.items():
            if t["kind"] != "funcdef" or name not in self.type_home:
                continue
            owner, _, rest = name.partition("_")
            if rest and owner in self.header_files:
                self.funcdef_alias[name] = ("%s::%s" % (owner, rest), self.header_files[owner])
            else:
                self.funcdef_alias[name] = (name, self.tu_header(self.type_home[name]))
        # A funcdef whose own `using` cannot be spelled gets no alias, so whatever names it is
        # left out as unmappable instead of naming an alias that is never declared. Dropping one
        # can strand a funcdef that names it, hence the repeat.
        dropped = True
        while dropped:
            dropped = False
            for name, (alias, header) in sorted(self.funcdef_alias.items()):
                try:
                    self.funcdef_using(Declarations(self, module_of(header)), name, alias)
                except Unmappable as exc:
                    del self.funcdef_alias[name]
                    self.report["left out: unmappable type"].append("funcdef %s (%s)" % (name, exc))
                    dropped = True

    def funcdef_using(self, decls, name, alias):
        t = self.model.types[name]
        params = decls.types_only(t.get("params", []))
        if t.get("variadic"):
            params.append("...")
        return "using %s = %s(%s);" % (alias, decls.type_ref(t["ret"]), ", ".join(params))

    def method_entry(self, decls, f, name=None, virtual=None):
        ret, params, types = decls.signature(f)
        return {"name": name or f["method"], "ret": ret, "params": params, "types": types,
                "static": not f.get("receiver"), "virtual": virtual, "addr": f["addr"]}

    def render_class(self, cls, polymorphic, emit):
        path = self.header_files[cls]
        module = module_of(path)
        decls = Declarations(self, module)
        parent = self.model.parent(cls)
        if parent and parent not in self.header_files:
            self.report["parent outside the scaffold"].append("%s : %s" % (cls, parent))
            parent = None
        base_spelled = None
        if parent:
            decls.headers.add(self.header_files[parent])
            base_spelled = decls.qualify(parent)

        ctors, dtor, copy_ctor, resolved, plain = [], None, False, [], []
        seen, handled = set(), set()

        # Virtuals: every slot this class introduces or overrides, named and
        # typed once per hierarchy by plan_virtuals.
        for slot in self.vtable_of.get(cls, {}).get("slots", []):
            intro = self.introducer(cls, slot["offset"])
            if (intro, slot["offset"]) in self.editor_slots:
                continue
            decl = self.virtual_decl.get((intro, slot["offset"]))
            f = self.slot_method(slot)
            # A foreign slot is a body shared with a sibling class; it is still
            # this class's override.
            own = f if f is not None and (f.get("cls") == cls or slot.get("foreign")) else None
            if slot.get("pure"):
                if intro != cls:
                    continue
                kind = "pure"
            elif own is None or re.match(r"^dtor\d*$", own["method"]):
                continue
            elif intro == cls:
                kind = "virtual"
            elif own["addr"] in self.model.in_scope:
                kind = "override"
            else:
                continue
            if decl is None:
                self.report["virtual slot with no usable signature"].append("%s+%d" % (cls, slot["offset"]))
                continue
            name, source = decl
            if f is not None:
                handled.add(f["addr"])
                if kind == "override" and f["method"] == name and signature_key(f) != signature_key(source):
                    self.report["override typed differently from its base (Ghidra signature)"].append(
                        "%s vs %s" % (f["name"], source["name"]))
            try:
                entry = self.method_entry(decls, source, name=name, virtual=kind)
            except Unmappable as exc:
                self.report["left out: unmappable type"].append("%s (%s)" % (source["name"], exc))
                continue
            seen.add((entry["name"], tuple(entry["types"])))
            resolved.append(entry)

        above = self.virtuals_above(cls)
        for f in sorted(self.methods.get(cls, []), key=lambda f: f["addr"]):
            method = f["method"]
            if f["addr"] in handled:
                continue
            if parameter_key(f) in above.get(method, ()):
                # Outside the vtable in the binary, but C++ would make it an override.
                self.report["non-virtual with a base virtual's signature, left out (rename in Ghidra)"].append(
                    f["name"])
                continue
            try:
                # Compiler-generated specials are left to the compiler: a default
                # constructor or destructor that only returns `this`, and a copy
                # constructor or assignment that copies member by member without calling anything.
                if is_trivial(f) and (re.match(r"^dtor\d*$", method)
                                      or (re.match(r"^ctor\d*$", method) and not f.get("params"))):
                    continue
                if f["addr"] in self.model.copy_ctors and not f.get("calls"):
                    continue
                if is_copy_assignment(f):
                    continue
                if re.match(r"^ctor\d*$", method):
                    entry = self.method_entry(decls, f)
                    key = ("ctor", tuple(entry["types"]))
                    if key not in seen:
                        seen.add(key)
                        ctors.append(entry)
                elif re.match(r"^dtor\d*$", method):
                    dtor = True
                elif f["addr"] in self.model.copy_ctors:
                    copy_ctor = True
                elif self.model.is_public(f):
                    entry = self.method_entry(decls, f)
                    key = (entry["name"], tuple(entry["types"]))
                    if key not in seen:
                        seen.add(key)
                        plain.append(entry)
            except Unmappable as exc:
                self.report["left out: unmappable type"].append("%s (%s)" % (f["name"], exc))

        # A non-virtual that shares a base virtual's name would hide it. One that
        # calls the base implementation is a wider overload, not a misnamed override.
        unhidden = sorted({e["name"] for e in plain} & set(above) - {e["name"] for e in resolved})
        ancestors = self.model.ancestors(cls)
        for name in unhidden:
            base_impls = {f["addr"] for key, (n, _) in self.virtual_decl.items()
                          if n == name and key[0] in ancestors for f in self.virtual_impls[key]}
            calls = {c for f in self.methods.get(cls, []) if f["method"] == name for c in f.get("calls", [])}
            if not calls & base_impls:
                self.report["method shares a base virtual's name (check in Ghidra)"].append("%s::%s" % (cls, name))

        # Names brought in by `using` are overloaded too, so tests must pick one.
        names = collections.Counter(e["name"] for e in resolved + plain) + collections.Counter(unhidden)
        lines = []
        if parent:
            lines += ["    using %s::%s;" % (base_spelled, name) for name in unhidden]
            if unhidden:
                lines.append("")
        for alias_name, (alias, header) in sorted(self.funcdef_alias.items()):
            if header == path and alias.startswith(cls + "::"):
                lines.append("    " + self.funcdef_using(decls, alias_name, alias.split("::", 1)[1]))
        if lines:
            lines.append("")
        for e in ctors:
            explicit = "explicit " if len(e["params"]) == 1 and e["params"][0] != "..." else ""
            lines.append("    %s%s(%s);" % (explicit, cls, ", ".join(e["params"])))
        if copy_ctor:
            # A copy that does real work needs a matching assignment; the
            # original's implicit one copied member by member.
            lines.append("    %s(const %s &other);" % (cls, cls))
            lines.append("    %s &operator=(const %s &other);" % (cls, cls))
        is_poly = cls in polymorphic
        if dtor or is_poly:
            parent_poly = parent in polymorphic if parent else False
            if is_poly and parent_poly:
                lines.append("    ~%s() override;" % cls)
            elif is_poly:
                lines.append("    virtual ~%s();" % cls)
            else:
                lines.append("    ~%s();" % cls)
        if lines and (resolved or plain):
            lines.append("")
        for e in resolved:
            head = "virtual " if e["virtual"] in ("virtual", "pure") else ""
            tail = {"override": " override", "pure": " = 0"}.get(e["virtual"], "")
            lines.append("    %s%s%s(%s)%s;" % (head, pointer_join(e["ret"]), e["name"], ", ".join(e["params"]), tail))
        if resolved and plain:
            lines.append("")
        for e in plain:
            head = "static " if e["static"] else ""
            lines.append("    %s%s%s(%s);" % (head, pointer_join(e["ret"]), e["name"], ", ".join(e["params"])))

        # Nothing public to declare yet: fwd.h names it, and an empty definition
        # would claim a complete type before its members exist. A base class
        # still needs one for its derived classes.
        if not lines and not any(self.model.parent(c) == cls for c in self.classes):
            return

        keyword = "struct" if self.model.types[cls]["kind"] == "struct" else "class"
        inheritance = " : public %s" % base_spelled if parent else ""
        body = ["%s %s%s {" % (keyword, cls, inheritance)]
        if lines:
            if keyword == "class":
                body.append("public:")
            body.extend(lines)
        body.append("};")
        emit(path, self.header_text(decls, path, module, body))

        abstract = any(e["virtual"] == "pure" for e in resolved)
        self.emit_class_test(emit, cls, path, module, parent, base_spelled,
                             is_poly, abstract, ctors, resolved + plain, names)

    def render_tu(self, tu, emit):
        path = self.tu_header(tu)
        module = module_of(tu)
        decls = Declarations(self, module)
        lines, seen, entries = [], set(), []
        for alias_name, (alias, header) in sorted(self.funcdef_alias.items()):
            if header == path and "::" not in alias:
                lines.append(self.funcdef_using(decls, alias_name, alias))
        if lines:
            lines.append("")
        for f in sorted(self.free[tu], key=lambda f: f["addr"]):
            if not self.model.is_public(f):
                continue
            try:
                ret, params, types = decls.signature(f)
            except Unmappable as exc:
                self.report["left out: unmappable type"].append("%s (%s)" % (f["name"], exc))
                continue
            name = f["method"]
            if name in CPP_KEYWORDS:
                self.report["name is a C++ keyword (rename in Ghidra)"].append(f["name"])
                continue
            key = (name, tuple(types))
            if key in seen:
                continue
            seen.add(key)
            entries.append({"name": name, "ret": ret, "types": types, "static": True})
            lines.append("%s%s(%s);" % (pointer_join(ret), name, ", ".join(params)))
        if not entries and not lines:
            return
        emit(path, self.header_text(decls, path, module, lines))
        self.emit_tu_test(emit, tu, path, module, entries)

    def header_text(self, decls, path, module, body):
        includes = sorted(h for h in decls.headers if h != path)
        fwd = sorted("%s/fwd.h" % m for m in decls.fwd_modules)
        project = sorted(set(includes + fwd))
        out = ["#pragma once", ""]
        if project:
            out += ['#include "%s"' % h for h in project] + [""]
        if decls.system_includes:
            out += ["#include %s" % h for h in sorted(decls.system_includes)] + [""]
        out += ["namespace nocturne::%s {" % module, ""] + body + ["", "} // namespace nocturne::%s" % module]
        return "\n".join(out) + "\n"

    def render_fwd(self, emit, root):
        by_module = collections.defaultdict(list)
        for name, home in self.type_home.items():
            kind = self.model.types[name]["kind"]
            if kind in ("class", "struct", "union", "enum"):
                by_module[module_of(home)].append(name)
        for module, names in sorted(by_module.items()):
            if module == PLATFORM_MODULE:
                self.check_platform_fwd(names, root)
                continue
            lines, needs_cstdint = [], False
            hand_written = HAND_WRITTEN_CLASSES.get(module, {})
            for name in sorted(set(names) | set(hand_written)):
                if name in hand_written:
                    lines.append(hand_written[name].format(name))
                    needs_cstdint = needs_cstdint or "std::" in hand_written[name]
                    continue
                t = self.model.types[name]
                if t["kind"] == "enum":
                    width = {1: "std::int8_t", 2: "std::int16_t"}.get(t.get("size"), "std::int32_t")
                    lines.append("enum class %s : %s;" % (name, width))
                    needs_cstdint = True
                else:
                    lines.append("%s %s;" % (t["kind"], name))
            out = ["#pragma once", ""]
            if needs_cstdint:
                out += ["#include <cstdint>", ""]
            out += ["namespace nocturne::%s {" % module, ""] + lines + ["", "} // namespace nocturne::%s" % module]
            emit(os.path.join(module, "fwd.h"), "\n".join(out) + "\n")

    def check_platform_fwd(self, names, root):
        path = os.path.join(root, PLATFORM_MODULE, "fwd.h")
        text = ""
        if os.path.exists(path):
            with open(path, encoding="utf-8") as f:
                text = f.read()
        for name in sorted(names):
            if not re.search(r"\b(class|struct|union|enum class)\s+%s\b" % re.escape(name), text):
                self.report["homed in platform/ but not declared in platform/fwd.h"].append(name)

    # -- tests ------------------------------------------------------------

    def signature_check(self, owner, e, overloaded):
        params = ", ".join(e["types"])
        if e.get("static"):
            pointer = "%s(*)(%s)" % (pointer_join(e["ret"]), params)
            target = "&%s%s" % (owner + "::" if owner else "", e["name"])
        else:
            pointer = "%s(%s::*)(%s)" % (pointer_join(e["ret"]), owner, params)
            target = "&%s::%s" % (owner, e["name"])
        if overloaded:
            # A template argument of the pointer's type picks the overload, as a cast would.
            return "static_assert(std::is_same_v<std::integral_constant<%s, %s>::value_type, %s>);" % (
                pointer, target, pointer)
        return "static_assert(std::is_same_v<decltype(%s), %s>);" % (target, pointer)

    def emit_class_test(self, emit, cls, path, module, parent, base_spelled, is_poly, abstract, ctors, members, names):
        cases = []
        if parent:
            cases.append(("DerivesFrom%s" % parent, ["static_assert(std::is_base_of_v<%s, %s>);" % (base_spelled, cls)]))
        if is_poly:
            cases.append(("HasVirtualDestructor", ["static_assert(std::has_virtual_destructor_v<%s>);" % cls]))
        cases.append(("IsAbstract" if abstract else "IsConcrete",
                      ["static_assert(%sstd::is_abstract_v<%s>);" % ("" if abstract else "!", cls)]))
        if ctors and not abstract:
            checks = []
            for e in ctors:
                if "..." in e["types"] or any(not t.endswith("*") and "::" not in t and t[:1].isupper() for t in e["types"]):
                    continue
                checks.append("static_assert(std::is_constructible_v<%s>);" % ", ".join([cls] + e["types"]))
            if checks:
                cases.append(("Constructors", checks))
        if members:
            cases.append(("PublicInterface", [self.signature_check(cls, e, names[e["name"]] > 1) for e in members]))
        self.emit_test(emit, path, module, cls, cases)

    def emit_tu_test(self, emit, tu, path, module, entries):
        names = collections.Counter(e["name"] for e in entries)
        checks = [self.signature_check(None, e, names[e["name"]] > 1) for e in entries]
        # Module-prefixed so a stem such as `3d` still makes a valid identifier.
        parts = [module] + re.split(r"[^A-Za-z0-9]", tu_stem(tu))
        suite = "".join(part[:1].upper() + part[1:] for part in parts if part) + "Functions"
        self.emit_test(emit, path, module, suite, [("PublicInterface", checks)])

    def emit_test(self, emit, path, module, suite, cases):
        out = ['#include "%s"' % path, "", "#include <gtest/gtest.h>", "", "#include <type_traits>", "",
               "namespace nocturne::%s {" % module, "namespace {", ""]
        for name, checks in cases:
            out.append("TEST(%s, %s) {" % (suite, name))
            out += ["    " + c for c in checks]
            out += ["}", ""]
        out += ["} // namespace", "} // namespace nocturne::%s" % module]
        test_path = os.path.join("tests", os.path.splitext(path)[0] + "_test.cpp")
        emit(test_path, "\n".join(out) + "\n")


def stale_files(root, planned):
    """Generated files under the module trees that nothing plans any more.

    Only headers and interface tests are candidates; implementation files,
    platform/, the hand-written directories and fwd.h, which also declares
    classes added by hand, are never touched. Neither is a header the
    recreation's own code includes, nor a test whose implementation file
    exists: both are ported code the scaffold never planned. A test is an
    interface test only in the shape the scaffold writes, including nothing
    of the project's but the header it mirrors, and it goes only with that
    header.
    """
    included = included_headers(root)

    def candidates(base, suffix):
        for module in MODULE_LAYERS:
            if module == PLATFORM_MODULE:
                continue
            for dirpath, _, filenames in os.walk(os.path.join(root, base, module)):
                for name in filenames:
                    relpath = os.path.relpath(os.path.join(dirpath, name), root)
                    if (name.endswith(suffix) and name != "fwd.h" and relpath not in planned
                            and os.path.dirname(relpath) not in HAND_WRITTEN_DIRS):
                        yield relpath

    headers = {h for h in candidates("", ".h") if h not in included}
    tests = set()
    for relpath in candidates("tests", "_test.cpp"):
        header = tested_source(relpath)[:-len(".cpp")] + ".h"
        if os.path.exists(os.path.join(root, tested_source(relpath))) or header in planned:
            continue
        with open(os.path.join(root, relpath), encoding="utf-8") as f:
            project_includes = re.findall(r'^#include "([^"]+)"', f.read(), re.M)
        if project_includes == [header] and (header in headers or not os.path.exists(os.path.join(root, header))):
            tests.add(relpath)
    return sorted(headers | tests)


def tested_source(relpath):
    """The implementation file a test mirrors: tests/a/b_test.cpp tests a/b.cpp."""
    if not relpath.startswith("tests/") or not relpath.endswith("_test.cpp"):
        return relpath
    return relpath[len("tests/"):-len("_test.cpp")] + ".cpp"


def included_headers(root):
    """Headers included by any header or source outside tests/."""
    included = set()
    for dirpath, dirnames, filenames in os.walk(root):
        relative = os.path.relpath(dirpath, root)
        if relative == "tests" or relative.startswith("tests" + os.sep):
            dirnames[:] = []
            continue
        for name in filenames:
            if name.endswith((".h", ".cpp")):
                with open(os.path.join(dirpath, name), encoding="utf-8") as f:
                    included.update(re.findall(r'^#include "([^"]+)"', f.read(), re.M))
    return included


def find_clang_format():
    """The clang-format of the LLVM release the recreation's presets build with.

    Releases format the same file differently, so the scaffold must write what
    the recreation's format-check accepts. None when that release isn't installed.
    """
    with open(os.path.join(OUTPUT, "CMakePresets.json"), encoding="utf-8") as f:
        presets = json.load(f)
    default = next(p for p in presets["configurePresets"] if p["name"] == "default")
    version = default["environment"]["NOCTURNE_LLVM_VERSION"]
    return shutil.which("clang-format-%s" % version)


def main(argv=None):
    parser = argparse.ArgumentParser(description=command_line.summary(__doc__, "\n\n"))
    parser.add_argument("--report-only", action="store_true", help="print the report, write nothing")
    parser.add_argument("--force", action="store_true", help="overwrite files that already exist")
    parser.add_argument("--prune", action="store_true",
                        help="delete generated headers and tests the scaffold no longer plans")
    parser.add_argument("--output", default=OUTPUT, help="recreation root (default: %(default)s)")
    args = parser.parse_args(argv)

    model = Model()
    scaffold = Scaffold(model)
    written, skipped, planned = [], [], []

    def emit(relpath, text):
        planned.append(relpath)
        if args.report_only:
            return
        path = os.path.join(args.output, relpath)
        if os.path.exists(path) and not args.force:
            skipped.append(relpath)
            return
        os.makedirs(os.path.dirname(path), exist_ok=True)
        with open(path, "w", encoding="utf-8") as f:
            f.write(text)
        written.append(relpath)

    scaffold.render(emit, args.output)
    stale = stale_files(args.output, set(planned))
    pruned = []
    if args.prune and not args.report_only:
        for relpath in stale:
            os.remove(os.path.join(args.output, relpath))
        pruned = stale
    elif stale:
        model.report["stale generated files (remove with --prune)"].extend(stale)
    if written:
        clang_format = find_clang_format()
        if clang_format is None:
            print("WARNING: the recreation's clang-format not found; written files are unformatted")
        else:
            paths = [os.path.join(args.output, p) for p in written]
            for i in range(0, len(paths), 200):
                subprocess.run([clang_format, "-i", "--style=file"] + paths[i:i + 200], check=True)

    headers = [p for p in planned if p.endswith(".h")]
    tests = [p for p in planned if p.endswith("_test.cpp")]
    print("in scope: %d functions, %d classes" % (len(model.in_scope), len(scaffold.classes)))
    print("files: %d headers, %d tests" % (len(headers), len(tests)))
    if not args.report_only:
        print("written: %d, skipped (exists): %d, pruned: %d" % (len(written), len(skipped), len(pruned)))
    for section, items in sorted(model.report.items()):
        print("\n## %s (%d)" % (section, len(items)))
        for item in sorted(items):
            print("  " + item)
    return 0


if __name__ == "__main__":
    sys.exit(main())
