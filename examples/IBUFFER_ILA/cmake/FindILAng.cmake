# FindILAng.cmake - Find ILAng library and headers
# This module defines:
#  ILAng_FOUND - True if ILAng is found
#  ILAng_INCLUDE_DIRS - Include directories for ILAng
#  ILAng_LIBRARIES - Libraries to link against
#  ILAng_VERSION - Version of ILAng found

find_path(ILAng_INCLUDE_DIR
    NAMES ilang/ilang++.h
    HINTS
        ENV ILANG_ROOT
        /usr/local/include
        /usr/include
        /opt/local/include
    PATH_SUFFIXES ilang
)

find_library(ILAng_LIBRARY
    NAMES ilang
    HINTS
        ENV ILANG_ROOT
        /usr/local/lib
        /usr/lib
        /opt/local/lib
    PATH_SUFFIXES lib
)

# Extract version if possible
if(ILAng_INCLUDE_DIR AND EXISTS "${ILAng_INCLUDE_DIR}/ilang/config.h")
    file(READ "${ILAng_INCLUDE_DIR}/ilang/config.h" _ilang_config_content)
    string(REGEX MATCH "#define ILANG_VERSION_MAJOR ([0-9]+)" _ "${_ilang_config_content}")
    set(ILAng_VERSION_MAJOR ${CMAKE_MATCH_1})
    string(REGEX MATCH "#define ILANG_VERSION_MINOR ([0-9]+)" _ "${_ilang_config_content}")
    set(ILAng_VERSION_MINOR ${CMAKE_MATCH_1})
    string(REGEX MATCH "#define ILANG_VERSION_PATCH ([0-9]+)" _ "${_ilang_config_content}")
    set(ILAng_VERSION_PATCH ${CMAKE_MATCH_1})
    set(ILAng_VERSION "${ILAng_VERSION_MAJOR}.${ILAng_VERSION_MINOR}.${ILAng_VERSION_PATCH}")
endif()

include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(ILAng
    REQUIRED_VARS ILAng_LIBRARY ILAng_INCLUDE_DIR
    VERSION_VAR ILAng_VERSION
)

if(ILAng_FOUND)
    set(ILAng_LIBRARIES ${ILAng_LIBRARY})
    set(ILAng_INCLUDE_DIRS ${ILAng_INCLUDE_DIR})
    
    if(NOT TARGET ILAng::ilang)
        add_library(ILAng::ilang UNKNOWN IMPORTED)
        set_target_properties(ILAng::ilang PROPERTIES
            IMPORTED_LOCATION "${ILAng_LIBRARY}"
            INTERFACE_INCLUDE_DIRECTORIES "${ILAng_INCLUDE_DIR}"
        )
    endif()
endif()

mark_as_advanced(ILAng_INCLUDE_DIR ILAng_LIBRARY)