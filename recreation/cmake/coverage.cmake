# Runs the tests instrumented, then fails unless lines, functions and branches
# are all fully covered outside the paths listed in coverage_exclusions.txt, naming the lines and
# branches that aren't.

set(_profiles "${BINARY_DIR}/coverage")
file(REMOVE_RECURSE "${_profiles}")
file(MAKE_DIRECTORY "${_profiles}")

# Each test process writes its own profile, so they can run in parallel.
set(ENV{LLVM_PROFILE_FILE} "${_profiles}/%p.profraw")
# Every core, unless NOCTURNE_RECREATION_JOBS limits them, as recreation.sh's gates do.
cmake_host_system_information(RESULT _cores QUERY NUMBER_OF_LOGICAL_CORES)
if(NOT "$ENV{NOCTURNE_RECREATION_JOBS}" STREQUAL "")
    set(_cores "$ENV{NOCTURNE_RECREATION_JOBS}")
endif()
execute_process(COMMAND ctest -j ${_cores} --output-on-failure WORKING_DIRECTORY "${BINARY_DIR}"
                RESULT_VARIABLE _ctest)
if(_ctest)
    message(FATAL_ERROR "tests failed")
endif()

file(GLOB _raw "${_profiles}/*.profraw")
if(NOT _raw)
    message(FATAL_ERROR "no coverage profiles were written")
endif()
execute_process(COMMAND "${LLVM_PROFDATA}" merge -sparse ${_raw} -o "${_profiles}/merged.profdata"
                COMMAND_ERROR_IS_FATAL ANY)

set(_ignore "/tests/|/_deps/|/header_checks/")
file(STRINGS "${SOURCE_DIR}/coverage_exclusions.txt" _exclusions REGEX "^[^#]")
foreach(_line IN LISTS _exclusions)
    string(REGEX REPLACE "[ \t].*$" "" _path "${_line}")
    string(APPEND _ignore "|${_path}")
endforeach()

list(POP_FRONT TEST_BINARIES _first)
set(_objects "")
foreach(_binary IN LISTS TEST_BINARIES)
    list(APPEND _objects -object "${_binary}")
endforeach()

execute_process(
    COMMAND "${LLVM_COV}" export -summary-only "-instr-profile=${_profiles}/merged.profdata"
            "-ignore-filename-regex=${_ignore}" "${_first}" ${_objects}
    OUTPUT_VARIABLE _summary
    COMMAND_ERROR_IS_FATAL ANY)

set(_failed FALSE)
foreach(_metric lines functions branches)
    string(JSON _count GET "${_summary}" data 0 totals ${_metric} count)
    string(JSON _covered GET "${_summary}" data 0 totals ${_metric} covered)
    message(STATUS "${_metric}: ${_covered}/${_count}")
    if(NOT _covered EQUAL _count)
        set(_failed TRUE)
    endif()
endforeach()
if(NOT _failed)
    return()
endif()

# Each file short of full coverage, then its lines never run and its branches never taken each
# way. The report names files from the root they share, which the source or the build is under.
execute_process(
    COMMAND "${LLVM_COV}" report "-instr-profile=${_profiles}/merged.profdata"
            "-ignore-filename-regex=${_ignore}" "${_first}" ${_objects}
    OUTPUT_VARIABLE _report
    COMMAND_ERROR_IS_FATAL ANY)
string(REPLACE ";" "," _report "${_report}")
string(REGEX MATCHALL "[^\n]+" _rows "${_report}")
foreach(_row IN LISTS _rows)
    if(_row MATCHES "^TOTAL " OR NOT _row MATCHES " ([0-9]|[1-9][0-9])\\.[0-9]+%")
        continue()
    endif()
    string(REGEX REPLACE " .*$" "" _file "${_row}")
    message(STATUS "not fully covered: ${_file}")
    foreach(_root IN ITEMS "${SOURCE_DIR}" "${SOURCE_DIR}/.." "${BINARY_DIR}")
        if(EXISTS "${_root}/${_file}")
            execute_process(
                COMMAND "${LLVM_COV}" show -show-branches=count
                        "-instr-profile=${_profiles}/merged.profdata" "${_first}" ${_objects}
                        "${_root}/${_file}"
                OUTPUT_VARIABLE _shown)
            # A list would split the source at its semicolons.
            string(REPLACE ";" "@SEMICOLON@" _shown "${_shown}")
            string(REGEX MATCHALL
                   "\n *[0-9]+\\| +0\\|[^\n]*|\n[^\n]*Branch \\([0-9:]+\\): \\[(True: 0,|[^\n]*False: 0\\])[^\n]*"
                   _gaps "${_shown}")
            foreach(_gap IN LISTS _gaps)
                string(STRIP "${_gap}" _gap)
                string(REPLACE "@SEMICOLON@" ";" _gap "${_gap}")
                message(STATUS "    ${_gap}")
            endforeach()
            break()
        endif()
    endforeach()
endforeach()
message(FATAL_ERROR "coverage is below 100%")
