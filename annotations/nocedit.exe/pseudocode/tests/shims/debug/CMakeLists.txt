# The debug shims that read the game rather than drive it: the game's globals,
# the engine's console and the HUD's text are stood in for by debug_support.cpp,
# and the frame-rate overlay's clock is renamed in this directory's build of it
# for the stand to answer.
set_source_files_properties("${NOCTURNE_PSEUDOCODE_DIR}/shims/debug/perf_overlay.cpp"
    PROPERTIES COMPILE_DEFINITIONS
        "SDL_GetPerformanceCounter=debug_support_SDL_GetPerformanceCounter;SDL_GetPerformanceFrequency=debug_support_SDL_GetPerformanceFrequency")

nocturne_test_suite(shims_debug
    EXCLUDE "/test_(dump|debug_window|cutscene_sim|scene_overlay)\\.cpp$"
    SUBJECTS
        shims/debug/focus_trace.cpp
        shims/debug/net_trace.cpp
        shims/debug/perf_overlay.cpp
        shims/debug/sound_report.cpp
        shims/watcom/path.cpp
        shims/core/file_search.cpp
    SUPPORT
        debug_support.cpp
        ../core/screen_sprites_support.cpp
    LIBRARIES ${SDL2_LIBRARIES}
)

# The dump tools, a suite of their own since debug_support.cpp stands in for
# one of them. The game state and the decompiled calls are dump_support.cpp's,
# and the two SDL read-back calls are renamed in this directory's build of
# dump.cpp for it to answer.
set_source_files_properties("${NOCTURNE_PSEUDOCODE_DIR}/shims/debug/dump.cpp"
    PROPERTIES COMPILE_DEFINITIONS
        "SDL_GetRendererOutputSize=dump_support_SDL_GetRendererOutputSize;SDL_RenderReadPixels=dump_support_SDL_RenderReadPixels")

# The 2D a scene draws, kept for the locked frame, against a drawText and a
# CZThumb::render that ask it first, as the engine's do.
nocturne_test_suite(shims_debug_scene_overlay
    TESTS test_scene_overlay.cpp
    SUBJECTS
        shims/debug/scene_overlay.cpp
)

nocturne_test_suite(shims_debug_dump
    TESTS test_dump.cpp
    SUBJECTS
        shims/debug/dump.cpp
    SUPPORT
        dump_support.cpp
    LIBRARIES ${SDL2_LIBRARIES}
)

# The debug window, on SDL's dummy video driver: the game's globals, the
# frame-buffer mapping and the two views' renderers are debug_window_support.cpp's.
nocturne_test_suite(shims_debug_window
    TESTS test_debug_window.cpp
    SUBJECTS
        shims/debug/debug_window.cpp
    SUPPORT
        debug_window_support.cpp
    LIBRARIES ${SDL2_LIBRARIES}
)

# The cutscene simulation, playing a mission cutscene_sim_support.cpp stands in
# for. Its exit is renamed in this directory's build of cutscene_sim.cpp to one
# that throws, for a test to catch.
set_source_files_properties("${NOCTURNE_PSEUDOCODE_DIR}/shims/debug/cutscene_sim.cpp"
    PROPERTIES COMPILE_DEFINITIONS "NOCTURNE_CUTSCENE_SIM_EXIT=cutscene_sim_support_exit")
if(CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
    set_source_files_properties(
        "${NOCTURNE_PSEUDOCODE_DIR}/shims/debug/cutscene_sim.cpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/test_cutscene_sim.cpp"
        PROPERTIES COMPILE_OPTIONS "/EHc-")
endif()

nocturne_test_suite(shims_debug_cutscene_sim
    TESTS test_cutscene_sim.cpp
    SUBJECTS
        shims/debug/cutscene_sim.cpp
    SUPPORT
        cutscene_sim_support.cpp
)
