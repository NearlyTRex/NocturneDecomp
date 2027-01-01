# The saved game library, nocturne_savegame: every save format, and the conversions between them
# (research/30-save_games). It depends on neither engine. The recreation and the decompilation each
# add this directory to their own build, with their own warnings and instrumentation.
#
# C++17, and nothing macOS 11's libc++ lacks: the decompilation builds it with its own settings.
file(GLOB _savegame_sources CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")
add_library(nocturne_savegame STATIC ${_savegame_sources})
# "savegame/save.h", from the directory that holds the shared libraries.
target_include_directories(nocturne_savegame PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/..")
set_target_properties(nocturne_savegame PROPERTIES CXX_STANDARD 17 CXX_STANDARD_REQUIRED ON)
