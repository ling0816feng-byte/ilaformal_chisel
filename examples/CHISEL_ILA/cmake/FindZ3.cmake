# Find Z3 theorem prover
# This module locates the Z3 SMT solver library and headers
# 
# Variables set by this module:
#   Z3_FOUND          - True if Z3 was found
#   Z3_INCLUDE_DIRS   - Include directories for Z3
#   Z3_LIBRARIES      - Libraries to link against Z3
#   Z3_VERSION        - Version of Z3 found

find_path(Z3_INCLUDE_DIR
    NAMES z3++.h z3.h
    HINTS 
        ${Z3_ROOT}/include
        /usr/local/include
        /usr/include
        /opt/local/include
        $ENV{Z3_ROOT}/include
    DOC "Z3 include directory"
)

find_library(Z3_LIBRARY
    NAMES z3 libz3
    HINTS
        ${Z3_ROOT}/lib
        /usr/local/lib
        /usr/lib
        /opt/local/lib
        $ENV{Z3_ROOT}/lib
    DOC "Z3 library"
)

# Try to find Z3 version if possible
if(Z3_INCLUDE_DIR AND EXISTS "${Z3_INCLUDE_DIR}/z3_version.h")
    file(STRINGS "${Z3_INCLUDE_DIR}/z3_version.h" Z3_VERSION_MAJOR_LINE REGEX "^#define[ \t]+Z3_MAJOR_VERSION[ \t]+[0-9]+")
    file(STRINGS "${Z3_INCLUDE_DIR}/z3_version.h" Z3_VERSION_MINOR_LINE REGEX "^#define[ \t]+Z3_MINOR_VERSION[ \t]+[0-9]+")
    file(STRINGS "${Z3_INCLUDE_DIR}/z3_version.h" Z3_VERSION_PATCH_LINE REGEX "^#define[ \t]+Z3_BUILD_NUMBER[ \t]+[0-9]+")
    
    string(REGEX REPLACE "^#define[ \t]+Z3_MAJOR_VERSION[ \t]+([0-9]+)" "\\1" Z3_VERSION_MAJOR "${Z3_VERSION_MAJOR_LINE}")
    string(REGEX REPLACE "^#define[ \t]+Z3_MINOR_VERSION[ \t]+([0-9]+)" "\\1" Z3_VERSION_MINOR "${Z3_VERSION_MINOR_LINE}")
    string(REGEX REPLACE "^#define[ \t]+Z3_BUILD_NUMBER[ \t]+([0-9]+)" "\\1" Z3_VERSION_PATCH "${Z3_VERSION_PATCH_LINE}")
    
    set(Z3_VERSION "${Z3_VERSION_MAJOR}.${Z3_VERSION_MINOR}.${Z3_VERSION_PATCH}")
endif()

include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(Z3
    REQUIRED_VARS Z3_LIBRARY Z3_INCLUDE_DIR
    VERSION_VAR Z3_VERSION
)

if(Z3_FOUND)
    set(Z3_INCLUDE_DIRS ${Z3_INCLUDE_DIR})
    set(Z3_LIBRARIES ${Z3_LIBRARY})
    
    # Create imported target
    if(NOT TARGET Z3::z3)
        add_library(Z3::z3 UNKNOWN IMPORTED)
        set_target_properties(Z3::z3 PROPERTIES
            IMPORTED_LOCATION "${Z3_LIBRARY}"
            INTERFACE_INCLUDE_DIRECTORIES "${Z3_INCLUDE_DIR}"
        )
    endif()
endif()

mark_as_advanced(Z3_INCLUDE_DIR Z3_LIBRARY)