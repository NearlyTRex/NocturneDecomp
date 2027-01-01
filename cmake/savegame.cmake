# -----------------------------------------------------------------------------
# The saved game library the recreation shares, nocturne_savegame
# (shared/savegame/), built with the game's own flags. shims/game/save_format.cpp
# and save_slots.cpp are what use it.
# -----------------------------------------------------------------------------
add_subdirectory("${CMAKE_SOURCE_DIR}/shared/savegame" "${CMAKE_BINARY_DIR}/shared_savegame")
target_compile_options(nocturne_savegame PRIVATE
    ${NOCTURNE_COMMON_WARNINGS}
    ${NOCTURNE_SANITIZE_FLAGS}
    ${NOCTURNE_COVERAGE_FLAGS})
