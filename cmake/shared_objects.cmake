# -----------------------------------------------------------------------------
# Sharing game objects between the two flavours of a lane. The authenticity
# toggles reach every file through nocturne.h, but only a few hundred of the
# game's ~6,500 sources read one; the rest compile to the same object in both.
#
# Every exe build lists its game objects under build/<preset>/shared/, with what
# they were built from. One configured with NOCTURNE_SHARED_BUILD=<build dir> in
# the environment links that build's objects for the sources no toggle can reach,
# and compiles the rest. shared_objects.py decides which, and shares nothing when
# the builds differ in more than their toggles.
#
# The other build has to be up to date: nothing here rebuilds it. Leave it to
# package_release.sh, which builds one right after the other. It is read from the
# environment, not the cache, so that a later build of the directory by itself
# compiles everything again.
#
# Included before game_modules.cmake, which reads NOCTURNE_SOURCE_LISTS and calls
# nocturne_list_objects.
# -----------------------------------------------------------------------------
set(NOCTURNE_SHARED_BUILD "$ENV{NOCTURNE_SHARED_BUILD}")

set(NOCTURNE_SOURCE_LISTS "${NOCTURNE_GEN_DIR}")
set(NOCTURNE_SHARED_OBJECTS "")

# What the objects depend on, other than the sources. The flags are the ones that
# change how nocturne.h preprocesses.
separate_arguments(_flags NATIVE_COMMAND "${CMAKE_CXX_FLAGS}")
list(APPEND _flags "-std=gnu++17" "-I${NOCTURNE_INCLUDE_DIR}" "-I${NOCTURNE_SHIMS_DIR}"
    ${NOCTURNE_CODEGEN_FLAGS} ${NOCTURNE_SANITIZE_FLAGS})
if(CMAKE_CXX_COMPILER_TARGET)
    list(APPEND _flags "--target=${CMAKE_CXX_COMPILER_TARGET}")
endif()
if(CMAKE_SYSROOT)
    list(APPEND _flags "--sysroot=${CMAKE_SYSROOT}")
endif()
if(APPLE)
    foreach(_arch IN LISTS CMAKE_OSX_ARCHITECTURES)
        list(APPEND _flags -arch "${_arch}")
    endforeach()
    # Xcode's own clang finds no system header until it is told the SDK. CMake
    # tells it on every compile, even with CMAKE_OSX_SYSROOT left empty.
    set(_sdk "${CMAKE_OSX_SYSROOT}")
    if(NOT _sdk)
        execute_process(COMMAND xcrun --show-sdk-path
                        OUTPUT_VARIABLE _sdk OUTPUT_STRIP_TRAILING_WHITESPACE
                        ERROR_QUIET)
    endif()
    if(_sdk)
        list(APPEND _flags -isysroot "${_sdk}")
    endif()
endif()

get_directory_property(_options COMPILE_OPTIONS)
get_directory_property(_definitions COMPILE_DEFINITIONS)
if(_nocturne_authentic_defs)
    list(REMOVE_ITEM _definitions ${_nocturne_authentic_defs})
endif()
set(_info "compiler=${CMAKE_CXX_COMPILER}\n")
foreach(_flag IN LISTS _flags)
    string(APPEND _info "flag=${_flag}\n")
endforeach()
foreach(_define IN LISTS _nocturne_authentic_defs)
    string(APPEND _info "define=${_define}\n")
endforeach()
string(APPEND _info
    "identity=${CMAKE_CXX_COMPILER_VERSION}\n"
    "identity=${CMAKE_BUILD_TYPE}\n"
    "identity=${CMAKE_OSX_DEPLOYMENT_TARGET}\n"
    "identity=${CMAKE_INTERPROCEDURAL_OPTIMIZATION}\n"
    "identity=${_options}\n"
    "identity=${_definitions}\n")
set(_shared_dir "${CMAKE_BINARY_DIR}/shared")
file(MAKE_DIRECTORY "${_shared_dir}")
file(WRITE "${_shared_dir}/build.txt" "${_info}")

if(NOCTURNE_SHARED_BUILD)
    execute_process(
        COMMAND "${Python3_EXECUTABLE}"
                "${CMAKE_SOURCE_DIR}/cmake/shared_objects.py"
                --shared     "${NOCTURNE_SHARED_BUILD}/shared"
                --build-info "${_shared_dir}/build.txt"
                --header     "${NOCTURNE_INCLUDE_DIR}/nocturne.h"
                --lists      "${NOCTURNE_GEN_DIR}"
                --out-dir    "${NOCTURNE_GEN_DIR}/own"
                ${NOCTURNE_MODULES}
        RESULT_VARIABLE _shared_rc
        OUTPUT_VARIABLE _shared_out
        ERROR_VARIABLE  _shared_err)
    if(NOT _shared_rc EQUAL 0)
        message(FATAL_ERROR "shared_objects.py failed:\n${_shared_out}${_shared_err}")
    endif()
    if(_shared_err)
        message(WARNING "${_shared_err}")
    endif()
    string(STRIP "${_shared_out}" _shared_out)
    message(STATUS "game objects from ${NOCTURNE_SHARED_BUILD}: ${_shared_out}")
    set(NOCTURNE_SOURCE_LISTS "${NOCTURNE_GEN_DIR}/own")
    file(STRINGS "${NOCTURNE_GEN_DIR}/own/objects.txt" NOCTURNE_SHARED_OBJECTS)
endif()

# Lists the objects one module compiles, for another build to share.
function(nocturne_list_objects module)
    file(GENERATE OUTPUT "${CMAKE_BINARY_DIR}/shared/objects_${module}.txt"
        CONTENT "$<JOIN:$<TARGET_OBJECTS:nocturne_${module}>,\n>\n")
endfunction()
