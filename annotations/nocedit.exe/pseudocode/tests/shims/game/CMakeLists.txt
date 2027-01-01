nocturne_test_suite(shims_game
    TESTS test_walk_turn.cpp test_walk_arrive.cpp test_walk_unpin.cpp test_platform_loop.cpp
          test_pad_tuning.cpp test_movie_audio.cpp test_movie_audio_saved.cpp
          test_reverb_setting.cpp test_reverb_setting_saved.cpp
    SUBJECTS
        # Arithmetic on two arguments; no engine state.
        shims/game/walk_turn.cpp
        # Arithmetic on three arguments; no engine state.
        shims/game/walk_arrive.cpp
        # A walker's place, facing and walk fields; no engine calls.
        shims/game/walk_unpin.cpp
        # A platform's state, events and travel times; no engine state.
        shims/game/platform_loop.cpp
        # Read nocturne.ini through a stand-in for the engine's CIni.
        shims/game/pad_tuning.cpp
        shims/game/movie_audio.cpp
        shims/game/reverb_setting.cpp
        shims/core/ini_setting.cpp
        shims/watcom/path.cpp
        shims/core/file_search.cpp
    SUPPORT
        ../gl/ini_support.cpp
        sound_support.cpp
)

# The heroes, the mission and the sound cues: the engine calls they make, and
# the other game shims they lean on, are game_support.cpp's; their classes are
# class_support.cpp's. The Watcom runtime brings _stricmp, and the path
# resolver the leaf of a sound's name.
nocturne_test_suite(shims_game_heroes
    TESTS test_goggles_camera_hold.cpp test_hero_slot.cpp test_hero_breath.cpp
          test_hero_svetlana.cpp test_hq_weapon.cpp test_item_names.cpp test_hero_frame.cpp
          test_hero_baron.cpp test_hero_shove.cpp test_attract.cpp test_helper_death.cpp
          test_hero_death.cpp test_script_quirks.cpp test_script_cue.cpp
          test_status_bar.cpp
    SUBJECTS
        shims/game/goggles_camera_hold.cpp
        shims/game/hero_slot.cpp
        shims/game/hero_breath.cpp
        shims/game/hero_svetlana.cpp
        shims/game/hq_weapon.cpp
        shims/game/item_names.cpp
        shims/game/hero_frame.cpp
        shims/game/hero_baron.cpp
        shims/game/hero_shove.cpp
        shims/game/attract.cpp
        shims/game/helper_death.cpp
        shims/game/hero_death.cpp
        shims/game/script_quirks.cpp
        shims/game/script_cue.cpp
        shims/game/status_bar.cpp
        shims/watcom/crt.cpp
        shims/watcom/path.cpp
        shims/core/file_search.cpp
    SUPPORT
        game_support.cpp
        hero_support.cpp
        class_support.cpp
        ../watcom/rng_audit_support.cpp
)

# What the heroes do: motion, melee, interaction, items, weapons, lights, falls,
# grabs and Moloch. They call one another, and the engine calls they make are
# behaviour_support.cpp's. The light-filter replay matches commands without
# case through core/ascii_case.h; the weapon names go through the Watcom
# runtime's _stricmp.
set(_behaviour_subjects
    shims/game/hero_weapon.cpp
    shims/game/hero_colonel.cpp
    shims/game/hero_gabriella.cpp
    shims/watcom/crt.cpp
    shims/watcom/path.cpp
    shims/core/file_search.cpp
    shims/game/hero_motion.cpp
    shims/game/hero_melee.cpp
    shims/game/hero_interact.cpp
    shims/game/hero_items.cpp
    shims/game/goggle_look.cpp
    shims/game/gun_flashlight.cpp
    shims/game/light_filter_load.cpp
    shims/game/actor_delete.cpp
    shims/game/hero_light.cpp
    shims/game/hero_fall.cpp
    shims/game/hero_grab.cpp
    shims/game/hero_moloch.cpp
    shims/game/hero_shove.cpp
    shims/game/hero_slot.cpp)
set(_behaviour_support behaviour_support.cpp hero_support.cpp class_support.cpp
    ../watcom/rng_audit_support.cpp)

nocturne_test_suite(shims_game_behaviour
    TESTS test_hero_motion.cpp test_hero_melee.cpp test_hero_interact.cpp test_hero_items.cpp
          test_goggle_look.cpp test_gun_flashlight.cpp test_light_filter_load.cpp
          test_actor_delete.cpp test_hero_light.cpp test_hero_fall.cpp test_hero_grab.cpp
          test_hero_moloch.cpp test_hero_weapon.cpp test_hero_colonel.cpp test_hero_gabriella.cpp
    SUBJECTS ${_behaviour_subjects}
    SUPPORT ${_behaviour_support}
)

# The same, with the additions off; and with the additions on but the shipped
# damage rules inside them, which the first set would compile away.
nocturne_test_suite(shims_game_behaviour_authentic
    TESTS test_behaviour_authentic.cpp
    SUBJECTS ${_behaviour_subjects}
    SUPPORT ${_behaviour_support}
    DEFINITIONS
        NOCTURNE_AUTHENTIC_HERO_ACTIONS=1 NOCTURNE_AUTHENTIC_LIGHT_FILTER_LOAD=1
        NOCTURNE_AUTHENTIC_ACTOR_DELETE=1 NOCTURNE_AUTHENTIC_BOTTOMLESS_FALL=1
)

nocturne_test_suite(shims_game_behaviour_authentic_damage
    TESTS test_behaviour_authentic_damage.cpp
    SUBJECTS ${_behaviour_subjects}
    SUPPORT ${_behaviour_support}
    DEFINITIONS
        NOCTURNE_AUTHENTIC_GOD_MODE_FALL=1 NOCTURNE_AUTHENTIC_FATAL_FALL_HEAL=1
        NOCTURNE_AUTHENTIC_FRIENDLY_FIRE=1 NOCTURNE_AUTHENTIC_NETPLAY=1
)

# The warps, the story list and the save slots, which share the pick list and
# the chapter table: the engine's lists, file finder and dialogs are
# menus_support.cpp's, the settings go through a stand-in for the engine's CIni,
# and the Watcom runtime brings _stricmp, _localtime and _strftime.
set(_menus_subjects
    shims/game/warps.cpp
    shims/game/chapter_select.cpp
    shims/game/save_slots.cpp
    shims/game/save_format.cpp
    shims/core/version.cpp
    shims/core/ini_setting.cpp
    shims/watcom/crt.cpp
    shims/watcom/path.cpp
    shims/core/file_search.cpp)
set(_menus_support menus_support.cpp ../gl/ini_support.cpp ../watcom/rng_audit_support.cpp)

nocturne_test_suite(shims_game_menus
    TESTS test_warps.cpp test_chapter_select.cpp test_save_slots.cpp
    SUBJECTS ${_menus_subjects}
    SUPPORT ${_menus_support}
    LIBRARIES nocturne_savegame
)

nocturne_test_suite(shims_game_menus_authentic
    TESTS test_menus_authentic.cpp
    SUBJECTS ${_menus_subjects}
    SUPPORT ${_menus_support}
    DEFINITIONS
        NOCTURNE_AUTHENTIC_CHEAT_MENU=1 NOCTURNE_AUTHENTIC_SAVE_SLOTS=1
        NOCTURNE_AUTHENTIC_AUTOSAVE=1 NOCTURNE_AUTHENTIC_MENU_FONT=1
    LIBRARIES nocturne_savegame
)

nocturne_test_suite(shims_game_menus_authentic_single_player
    TESTS test_menus_authentic_single_player.cpp
    SUBJECTS ${_menus_subjects}
    SUPPORT ${_menus_support}
    DEFINITIONS NOCTURNE_AUTHENTIC_MENU=1
    LIBRARIES nocturne_savegame
)

# The front end's pages and the loop that runs them, the key bindings and the
# names keys are shown by, over the menu routine, the renderer, the mixer and
# the shims front_support.cpp stands in for. The attract movie's log line goes
# through the path resolver.
nocturne_test_suite(shims_game_front
    TESTS test_menu_page.cpp test_main_menu.cpp test_options_menu.cpp test_sound_options.cpp
          test_control_options.cpp test_key_names.cpp
    SUBJECTS
        shims/core/menu_page.cpp
        shims/core/menu_screen.cpp
        shims/game/main_menu.cpp
        shims/game/options_menu.cpp
        shims/game/sound_options.cpp
        shims/game/control_options.cpp
        shims/game/bindings.cpp
        shims/game/key_names.cpp
        shims/watcom/path.cpp
        shims/core/file_search.cpp
    SUPPORT
        front_support.cpp
        ../core/screen_sprites_support.cpp
)

# F4, F7 and F8, and the quick help listing every key, against the keys, the
# messages, the text routines and the shims hotkeys_support.cpp stands in for.
nocturne_test_suite(shims_game_hotkeys
    TESTS test_hotkeys.cpp test_keys_help.cpp
    SUBJECTS
        shims/game/hotkeys.cpp
        shims/game/keys_help.cpp
        shims/game/bindings.cpp
    SUPPORT
        hotkeys_support.cpp
)

# Ctrl+H's set lights, put out and given back; no engine state.
nocturne_test_suite(shims_game_set_lights
    TESTS test_set_lights.cpp
    SUBJECTS
        shims/game/set_lights.cpp
)

# The frame on screen saved under screenshots\, against a frame read back and a
# PNG writer screenshot_support.cpp stands in for; the real path resolver.
nocturne_test_suite(shims_game_screenshot
    TESTS test_screenshot.cpp
    SUBJECTS
        shims/game/screenshot.cpp
        shims/watcom/path.cpp
        shims/core/file_search.cpp
    SUPPORT
        screenshot_support.cpp
)

# Camera movement, the player's look and the widescreen crop's at the focus,
# against the camera, the projection, the stick, the map and the crop
# view_support.cpp stands in for. The settings go through a stand-in for the
# engine's CIni.
nocturne_test_suite(shims_game_view
    TESTS test_movement.cpp test_view_look.cpp test_widescreen_focus.cpp
    SUBJECTS
        shims/game/movement.cpp
        shims/game/view_look.cpp
        shims/game/widescreen_focus.cpp
        shims/core/ini_setting.cpp
        shims/watcom/path.cpp
        shims/core/file_search.cpp
    SUPPORT
        view_support.cpp
        hero_support.cpp
        class_support.cpp
        ../gl/ini_support.cpp
)

# The in-game HUD and the boxes it is laid out in, against the fonts, bitmaps,
# inventory lookups, UI scaling and overlay pass hud_support.cpp stands in for,
# and the party hero_support.cpp builds.
nocturne_test_suite(shims_game_hud
    TESTS test_hud.cpp
    SUBJECTS
        shims/game/hud.cpp
        shims/core/hud_layout.cpp
    SUPPORT
        hud_support.cpp
        hero_support.cpp
        class_support.cpp
)

# A pushed box's scrape, against a box whose sound calls the test answers.
nocturne_test_suite(shims_game_box_push
    TESTS test_box_push.cpp
    SUBJECTS
        shims/game/box_push.cpp
)

# Scripted walks across a save, and NPCs it caught mid-walk: the engine's class
# tests are class_support.cpp's.
nocturne_test_suite(shims_game_loaded_walkers
    TESTS test_loaded_walkers.cpp
    SUBJECTS
        shims/game/loaded_walkers.cpp
    SUPPORT class_support.cpp
)

nocturne_test_suite(shims_game_loaded_walkers_authentic
    TESTS test_loaded_walkers_authentic.cpp
    SUBJECTS
        shims/game/loaded_walkers.cpp
    SUPPORT class_support.cpp
    DEFINITIONS NOCTURNE_AUTHENTIC_LOAD_WALK=1
)

# What the additions keep in a save, and its set state's later versions, through
# the Watcom runtime's files; its rand() reports to a counter.
nocturne_test_suite(shims_game_save_blocks
    TESTS test_save_blocks.cpp
    SUBJECTS
        shims/game/save_blocks.cpp
        shims/game/set_state.cpp
        shims/watcom/crt.cpp
        shims/watcom/path.cpp
        shims/core/file_search.cpp
    SUPPORT ../watcom/rng_audit_support.cpp
)

nocturne_test_suite(shims_game_set_state_authentic
    TESTS test_set_state_authentic.cpp
    SUBJECTS
        shims/game/set_state.cpp
    DEFINITIONS NOCTURNE_AUTHENTIC_SET_STATE=1
)

# Saves in the recreation's format and out of it again, as real files through the
# Watcom runtime and the shared library; the error box is the test's own.
set(_save_format_subjects
    shims/game/save_format.cpp
    shims/core/version.cpp
    shims/watcom/crt.cpp
    shims/watcom/path.cpp
    shims/core/file_search.cpp)

nocturne_test_suite(shims_game_save_format
    TESTS test_save_format.cpp
    SUBJECTS ${_save_format_subjects}
    SUPPORT ../watcom/rng_audit_support.cpp
    LIBRARIES nocturne_savegame
)

nocturne_test_suite(shims_game_save_format_authentic
    TESTS test_save_format_authentic.cpp
    SUBJECTS ${_save_format_subjects}
    SUPPORT ../watcom/rng_audit_support.cpp
    DEFINITIONS NOCTURNE_AUTHENTIC_SAVE_FORMAT=1
    LIBRARIES nocturne_savegame
)

# Cloth that comes to rest against the body.
nocturne_test_suite(shims_game_cloth_settle
    TESTS test_cloth_settle.cpp
    SUBJECTS
        shims/game/cloth_settle.cpp
        # Where its log goes.
        shims/watcom/path.cpp
)

# The pause menu's hold on the sound, against a shutdown, init and mixer hold
# that only say they were called.
nocturne_test_suite(shims_game_pause_sound
    TESTS test_pause_sound.cpp
    SUBJECTS
        shims/game/pause_sound.cpp
    SUPPORT
        pause_sound_support.cpp
)

# The cheat presets, against the menu, the inventory and the world
# cheats_support.cpp stands in for. Their settings go through a stand-in for the
# engine's CIni, and the Watcom runtime brings _stricmp. Settings load once a
# process, so a saved INI is a binary of its own. The debug views the Debug page
# and the developer keys share come along.
set(_cheats_subjects
    shims/game/cheats.cpp
    shims/game/debug_views.cpp
    shims/core/ini_setting.cpp
    shims/watcom/crt.cpp
    shims/watcom/path.cpp
    shims/core/file_search.cpp)
set(_cheats_support cheats_support.cpp hero_support.cpp class_support.cpp
    ../gl/ini_support.cpp ../watcom/rng_audit_support.cpp)

nocturne_test_suite(shims_game_cheats
    TESTS test_cheats.cpp test_cheats_saved.cpp test_debug_views.cpp
    SUBJECTS ${_cheats_subjects}
    SUPPORT ${_cheats_support}
)

# Without them: the shipped game has no presets.
nocturne_test_suite(shims_game_cheats_authentic
    TESTS test_cheats_authentic.cpp
    SUBJECTS
        shims/game/cheats.cpp
    DEFINITIONS NOCTURNE_AUTHENTIC_CHEAT_MENU=1
)

# The controller, its SDL calls renamed in this directory's build of it for
# gamepad_support.cpp to answer, so no pad on the machine is ever opened. Its
# start-up runs once a process, so each way it can start is a binary of its own.
set(_gamepad_sdl
    SDL_SetHint SDL_InitSubSystem SDL_GetError SDL_RWFromFile
    SDL_GameControllerAddMappingsFromRW SDL_GetBasePath SDL_free SDL_NumJoysticks SDL_IsGameController SDL_GameControllerOpen
    SDL_GameControllerName SDL_GameControllerGetType SDL_GameControllerClose
    SDL_GameControllerGetAttached SDL_GameControllerGetButton SDL_GameControllerGetAxis
    SDL_GetKeyboardFocus SDL_GetTicks SDL_sqrtf)
list(TRANSFORM _gamepad_sdl REPLACE "^(.+)$" "\\1=gamepad_sdl_\\1")
set_source_files_properties("${NOCTURNE_PSEUDOCODE_DIR}/shims/game/gamepad.cpp"
    PROPERTIES COMPILE_DEFINITIONS "${_gamepad_sdl}")

nocturne_test_suite(shims_game_gamepad
    TESTS test_gamepad.cpp test_gamepad_mappings.cpp test_gamepad_no_base.cpp
          test_gamepad_no_subsystem.cpp
    SUBJECTS
        shims/game/gamepad.cpp
        shims/game/pad_tuning.cpp
        shims/core/ini_setting.cpp
        shims/watcom/path.cpp
        shims/core/file_search.cpp
    SUPPORT
        gamepad_support.cpp
        ../gl/ini_support.cpp
)

nocturne_test_suite(shims_game_gamepad_authentic
    TESTS test_gamepad_authentic.cpp
    SUBJECTS
        shims/game/gamepad.cpp
    SUPPORT
        gamepad_support.cpp
    DEFINITIONS NOCTURNE_AUTHENTIC_GAMEPAD=1
)

# The small shims with the shipped behaviour back.
nocturne_test_suite(shims_game_authentic
    TESTS test_game_authentic.cpp
    SUBJECTS
        shims/game/hero_svetlana.cpp
        shims/game/helper_death.cpp
        shims/game/script_cue.cpp
        shims/game/status_bar.cpp
        shims/game/movie_audio.cpp
        shims/core/ini_setting.cpp
        shims/watcom/path.cpp
        shims/core/file_search.cpp
    SUPPORT
        ../gl/ini_support.cpp
        sound_support.cpp
    DEFINITIONS
        NOCTURNE_AUTHENTIC_HERO_ACTIONS=1 NOCTURNE_AUTHENTIC_HELPER_DEATH=1
        NOCTURNE_AUTHENTIC_CUE_RETRIGGER=1 NOCTURNE_AUTHENTIC_STATUS_BAR_WIDTH=1
        NOCTURNE_AUTHENTIC_MENU=1
)

# The map, against a level and actors automap_support.cpp builds and the engine
# calls it stands in for.
nocturne_test_suite(shims_game_automap
    TESTS test_automap.cpp
    SUBJECTS
        shims/game/automap.cpp
    SUPPORT
        automap_support.cpp
        class_support.cpp
)

# Without it: the shipped game has no map.
nocturne_test_suite(shims_game_automap_authentic
    TESTS test_automap_authentic.cpp
    SUBJECTS
        shims/game/automap.cpp
    DEFINITIONS NOCTURNE_AUTHENTIC_AUTOMAP=1
)
