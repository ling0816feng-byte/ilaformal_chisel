cmake_minimum_required(VERSION 3.10)

project(
    IBufferILAVerification
    VERSION 1.0.0
    DESCRIPTION "XiangShan IBuffer ILA Verification Framework (Demo)"
    LANGUAGES CXX
)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Set build type if not set
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Compiler flags
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra")
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -g -O0 -DDEBUG")
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -O3 -DNDEBUG")

# Output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# Print project information
message(STATUS "==============================================")
message(STATUS "  ${PROJECT_DESCRIPTION}")
message(STATUS "==============================================")
message(STATUS "Version: ${PROJECT_VERSION}")
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Compiler: ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}")
message(STATUS "==============================================")

# Dependencies (Demo Mode)
find_package(Threads REQUIRED)

message(STATUS "==============================================")
message(STATUS "Demo Mode Configuration:")
message(STATUS "  • ILA framework: Simulated")
message(STATUS "  • BMC verification: Simulated")
message(STATUS "  • Z3 SMT solver: Mock implementation")
message(STATUS "  • Threading: Enabled")
message(STATUS "==============================================")
message(STATUS "This demo shows project structure and")
message(STATUS "verification framework design without")
message(STATUS "requiring actual ILAng/Z3 installation.")
message(STATUS "==============================================")

# Include directories
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/src)

# Compiler definitions
add_definitions(
    -DPROJECT_VERSION="${PROJECT_VERSION}"
    -DPROJECT_NAME="${PROJECT_NAME}"
    -DDEMO_MODE=1
)

# Source files
set(DEMO_SOURCES
    src/ibuffer_utils.cpp
    src/main_demo.cpp
)

# Create demo executable
add_executable(ibuffer_demo ${DEMO_SOURCES})
target_link_libraries(ibuffer_demo Threads::Threads)

# Custom targets for different demo modes
add_custom_target(demo_info
    COMMAND ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/ibuffer_demo --info
    DEPENDS ibuffer_demo
    COMMENT "Show IBuffer ILA model information"
)

add_custom_target(demo_verification
    COMMAND ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/ibuffer_demo --verify
    DEPENDS ibuffer_demo
    COMMENT "Run simulated verification demo"
)

add_custom_target(demo_all
    COMMAND ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/ibuffer_demo --all
    DEPENDS ibuffer_demo
    COMMENT "Run complete demonstration"
)

# Installation
install(TARGETS ibuffer_demo
    RUNTIME DESTINATION bin
    COMPONENT Runtime
)

# Documentation
install(FILES
    README.md
    PROJECT_SUMMARY.md
    LICENSE
    VERSION
    DESTINATION share/doc/${PROJECT_NAME}
    COMPONENT Documentation
)

message(STATUS "==============================================")
message(STATUS "Available demo targets:")
message(STATUS "  make demo_info        - Show model info")
message(STATUS "  make demo_verification - Run verification")
message(STATUS "  make demo_all         - Complete demo")
message(STATUS "  make install          - Install demo")
message(STATUS "==============================================")
message(STATUS "Usage after build:")
message(STATUS "  ./bin/ibuffer_demo --help")
message(STATUS "==============================================")