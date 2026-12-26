"""What the recreation's generated headers leave to hand-written code: the platform adapters and the common modules."""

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


def boundary_keys(f):
    """What PLATFORM_BOUNDARY can name a function by: its unit, its class, or itself."""
    cls = f.get("cls")
    qualified = "%s::%s" % (cls, f["method"]) if cls else f["method"]
    return f["tu"], cls, "%s:%s" % (f["tu"], qualified)


def boundary_destination(f):
    return next((PLATFORM_BOUNDARY[key] for key in boundary_keys(f) if key in PLATFORM_BOUNDARY), None)
