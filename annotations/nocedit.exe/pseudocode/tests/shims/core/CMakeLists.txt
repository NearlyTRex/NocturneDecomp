# A platform data directory, read when it is asked for from a variable the test
# sets, so a build with one and a build without are both reachable from here;
# and its message box, which message_support.cpp answers.
set_source_files_properties("${NOCTURNE_PSEUDOCODE_DIR}/shims/core/path_roots.cpp"
    PROPERTIES COMPILE_DEFINITIONS
        "NOCTURNE_DEFAULT_DATA_DIR=getenv(\"NOCTURNE_TEST_DEFAULT_DATA_DIR\");SDL_ShowSimpleMessageBox=message_support_SDL_ShowSimpleMessageBox")

# The version from nocturne_version.h beside this, which names it at run time.
set_source_files_properties("${NOCTURNE_PSEUDOCODE_DIR}/shims/core/version.cpp"
    PROPERTIES COMPILE_DEFINITIONS "NOCTURNE_VERSION_GENERATED=1")

nocturne_test_suite(shims_core
    EXCLUDE "/test_(console|ui_scale|menu_font|menu_font_saved|menu_font_negative|os_font|os_font_scale|menu_screen|menu_render|moon_render|front_end_layout|loading_screen|act_screens|calibration_screens|audio_backend|window_icon|hud_layout|message_lists|ini_setting|logging_setting|png_write|screen_sprites|screen_shapes|screen_shapes_line_step|screen_frame|screen_frame_views|screen_frame_keys|shift_jis)\\.cpp$"
    SUBJECTS
        # Reaches the filesystem but nothing else; tested against a directory
        # the test builds itself.
        shims/core/file_search.cpp
        # Where each root's copy of the directory is.
        shims/watcom/path.cpp
        # Asks the host, and fills MEMORYSTATUS from any figures it is given.
        shims/core/host_memory.cpp
        # Which directories those are.
        shims/core/path_roots.cpp
        # What the build is called, and what the host can report about itself.
        shims/core/version.cpp
        shims/core/heap_report.cpp
        shims/core/fpu_trap.cpp
        shims/core/crash_report.cpp
    SUPPORT
        version_support.cpp
        message_support.cpp
    LIBRARIES ${SDL2_LIBRARIES}
)

# The console, the HUD's scaling and the front end's fonts, layout and screens:
# the framebuffer, its mode and the engine's text and bitmap routines are
# ui_support.cpp's, and the settings go through a stand-in for the engine's
# CIni.
nocturne_test_suite(shims_core_ui
    TESTS test_console.cpp test_ui_scale.cpp test_menu_font.cpp test_menu_font_saved.cpp
          test_menu_font_negative.cpp test_os_font.cpp test_menu_screen.cpp
          test_front_end_layout.cpp test_os_font_scale.cpp test_ini_setting.cpp
          test_logging_setting.cpp
    SUBJECTS
        shims/core/console.cpp
        shims/core/logging_setting.cpp
        shims/core/ui_scale.cpp
        shims/core/os_font_scale.cpp
        shims/core/menu_font.cpp
        shims/core/menu_screen.cpp
        shims/core/front_end_layout.cpp
        shims/core/os_font.cpp
        shims/core/ini_setting.cpp
        shims/watcom/path.cpp
        shims/core/file_search.cpp
    SUPPORT
        ui_support.cpp
        screen_sprites_support.cpp
        ../gl/ini_support.cpp
)

# The engine's 2D as sprites, over the renderer and the sprites the test stands
# in for itself.
nocturne_test_suite(shims_core_screen_sprites
    TESTS test_screen_sprites.cpp
    SUBJECTS
        shims/core/screen_sprites.cpp
    LIBRARIES nocturne_xxhash
)

# The lines, glyphs and iris drawn as them; then with the shipped line's steps.
nocturne_test_suite(shims_core_screen_shapes
    TESTS test_screen_shapes.cpp
    SUBJECTS
        shims/core/screen_shapes.cpp
    SUPPORT
        screen_sprites_support.cpp
)
nocturne_test_suite(shims_core_screen_shapes_line_step
    TESTS test_screen_shapes_line_step.cpp
    SUBJECTS
        shims/core/screen_shapes.cpp
    SUPPORT
        screen_sprites_support.cpp
    DEFINITIONS NOCTURNE_AUTHENTIC_LINE_STEP=1
)

# The game's frame and the screen under a window, over a renderer the test
# stands in for; then beside the shipped debug views and screenshot key.
nocturne_test_suite(shims_core_screen_frame
    TESTS test_screen_frame.cpp
    SUBJECTS
        shims/core/screen_frame.cpp
    SUPPORT
        screen_sprites_support.cpp
)
nocturne_test_suite(shims_core_screen_frame_views
    TESTS test_screen_frame_views.cpp
    SUBJECTS
        shims/core/screen_frame.cpp
    SUPPORT
        screen_sprites_support.cpp
    DEFINITIONS NOCTURNE_AUTHENTIC_DEBUG_WINDOW=1
)
nocturne_test_suite(shims_core_screen_frame_keys
    TESTS test_screen_frame_keys.cpp
    SUBJECTS
        shims/core/screen_frame.cpp
    SUPPORT
        screen_sprites_support.cpp
    DEFINITIONS NOCTURNE_AUTHENTIC_HOTKEYS=1
)

# Pixels as a PNG, read back here as a reader would; no engine state.
nocturne_test_suite(shims_core_png_write
    TESTS test_png_write.cpp
    SUBJECTS
        shims/core/png_write.cpp
)

# The HUD's boxes, over the widescreen setting that decides its frame, read
# through a stand-in for the engine's CIni.
nocturne_test_suite(shims_core_hud_layout
    TESTS test_hud_layout.cpp
    SUBJECTS
        shims/core/hud_layout.cpp
        shims/gl/widescreen.cpp
        shims/core/ini_setting.cpp
        shims/watcom/path.cpp
        shims/core/file_search.cpp
    SUPPORT
        ../gl/ini_support.cpp
)

# How a menu list is drawn and what a key does to it, over text routines and
# keys menu_render_support.cpp stands in for.
nocturne_test_suite(shims_core_menu_render
    TESTS test_menu_render.cpp
    SUBJECTS
        shims/core/menu_render.cpp
    SUPPORT
        menu_render_support.cpp
)

# The moon backdrop at the front end's layout, over the renderer, set, models
# and framebuffer moon_render_support.cpp stands in for.
nocturne_test_suite(shims_core_moon_render
    TESTS test_moon_render.cpp
    SUBJECTS
        shims/core/moon_render.cpp
    SUPPORT
        moon_render_support.cpp
        screen_sprites_support.cpp
)

# The loading pictures, the promo, the act's stats, the credits and the
# calibration screens at the front end's layout, over the layout, text, clock,
# keys, gamepad, sound and credits file screens_support.cpp stands in for.
nocturne_test_suite(shims_core_screens
    TESTS test_loading_screen.cpp test_act_screens.cpp test_calibration_screens.cpp
    SUBJECTS
        shims/core/loading_screen.cpp
        shims/core/act_screens.cpp
        shims/core/calibration_screens.cpp
    SUPPORT
        screens_support.cpp
        screen_sprites_support.cpp
)

# The audio backend's name and the window icon, their SDL calls renamed in this
# directory's build of them for sdl_support.cpp to answer.
set_source_files_properties("${NOCTURNE_PSEUDOCODE_DIR}/shims/core/audio_backend.cpp"
    PROPERTIES COMPILE_DEFINITIONS
        "SDL_WasInit=sdl_support_SDL_WasInit;SDL_GetCurrentAudioDriver=sdl_support_SDL_GetCurrentAudioDriver")
set_source_files_properties("${NOCTURNE_PSEUDOCODE_DIR}/shims/core/window_icon.cpp"
    PROPERTIES COMPILE_DEFINITIONS
        "SDL_CreateRGBSurfaceWithFormat=sdl_support_SDL_CreateRGBSurfaceWithFormat;SDL_SetWindowIcon=sdl_support_SDL_SetWindowIcon")

nocturne_test_suite(shims_core_sdl
    TESTS test_audio_backend.cpp test_window_icon.cpp
    SUBJECTS
        shims/core/audio_backend.cpp
        shims/core/window_icon.cpp
        # Where the debug log goes.
        shims/watcom/path.cpp
    SUPPORT
        sdl_support.cpp
    LIBRARIES ${SDL2_LIBRARIES}
)

# Shift-JIS through the host's converter, which the test can take away. On glibc
# the test's own iconv_open is found through dlsym.
nocturne_test_suite(shims_core_shift_jis
    TESTS test_shift_jis.cpp
    SUBJECTS
        shims/core/shift_jis.cpp
    LIBRARIES ${CMAKE_DL_LIBS} ${NOCTURNE_ICONV_LIBRARIES}
)

# The translations merged into the shipped message tables. The test owns the
# tables, the shipped file and the compiled-in lists.
nocturne_test_suite(shims_core_message_lists
    TESTS test_message_lists.cpp
    SUBJECTS
        shims/core/message_lists.cpp
        # Where the debug log goes.
        shims/watcom/path.cpp
    LIBRARIES nocturne_xxhash
)
