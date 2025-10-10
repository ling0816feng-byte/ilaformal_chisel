# FindZ3.cmake - Find Z3 SMT solver library and headers
# This module defines:
#  Z3_FOUND - True if Z3 is found
#  Z3_INCLUDE_DIRS - Include directories for Z3
#  Z3_LIBRARIES - Libraries to link against
#  Z3_VERSION - Version of Z3 found

find_path(Z3_INCLUDE_DIR
    NAMES z3++.h z3.h
    HINTS
        ENV Z3_ROOT
        /usr/local/include
        /usr/include
        /opt/local/include
    PATH_SUFFIXES z3
)

find_library(Z3_LIBRARY
    NAMES z3
    HINTS
        ENV Z3_ROOT
        /usr/local/lib
        /usr/lib
        /opt/local/lib
    PATH_SUFFIXES lib
)

# Try to find Z3 version
if(Z3_INCLUDE_DIR AND EXISTS "${Z3_INCLUDE_DIR}/z3_version.h")
    file(READ "${Z3_INCLUDE_DIR}/z3_version.h" _z3_version_content)
    string(REGEX MATCH "#define Z3_MAJOR_VERSION ([0-9]+)" _ "${_z3_version_content}")
    set(Z3_VERSION_MAJOR ${CMAKE_MATCH_1})
    string(REGEX MATCH "#define Z3_MINOR_VERSION ([0-9]+)" _ "${_z3_version_content}")
    set(Z3_VERSION_MINOR ${CMAKE_MATCH_1})
    string(REGEX MATCH "#define Z3_BUILD_NUMBER ([0-9]+)" _ "${_z3_version_content}")
    set(Z3_VERSION_PATCH ${CMAKE_MATCH_1})
    set(Z3_VERSION "${Z3_VERSION_MAJOR}.${Z3_VERSION_MINOR}.${Z3_VERSION_PATCH}")
elseif(Z3_LIBRARY)
    # Try to get version from z3 executable
    find_program(Z3_EXECUTABLE z3)
    if(Z3_EXECUTABLE)
        execute_process(
            COMMAND ${Z3_EXECUTABLE} -version
            OUTPUT_VARIABLE Z3_VERSION_OUTPUT
            ERROR_QUIET
            OUTPUT_STRIP_TRAILING_WHITESPACE
        )
        string(REGEX MATCH "Z3 version ([0-9]+\\.[0-9]+\\.[0-9]+)" _ "${Z3_VERSION_OUTPUT}")
        set(Z3_VERSION ${CMAKE_MATCH_1})
    endif()
endif()

include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(Z3
    REQUIRED_VARS Z3_LIBRARY Z3_INCLUDE_DIR
    VERSION_VAR Z3_VERSION
)

if(Z3_FOUND)
    set(Z3_LIBRARIES ${Z3_LIBRARY})
    set(Z3_INCLUDE_DIRS ${Z3_INCLUDE_DIR})
    
    if(NOT TARGET Z3::z3)
        add_library(Z3::z3 UNKNOWN IMPORTED)
        set_target_properties(Z3::z3 PROPERTIES
            IMPORTED_LOCATION "${Z3_LIBRARY}"
            INTERFACE_INCLUDE_DIRECTORIES "${Z3_INCLUDE_DIR}"
        )
    endif()
endif()

mark_as_advanced(Z3_INCLUDE_DIR Z3_LIBRARY Z3_EXECUTABLE)