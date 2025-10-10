# CMake configuration for Chisel ILA Verification Framework
# This builds a comprehensive framework for formal verification of Chisel designs

cmake_minimum_required(VERSION 3.12)
project(chisel_ila_framework)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set build type to Release for better performance if not specified
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Add compiler flags for optimization and warnings
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra")
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0 -DDEBUG")
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG")

# Print configuration info
message(STATUS "Building Chisel ILA Verification Framework")
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")

# Find required packages
find_package(PkgConfig REQUIRED)

# Find ILAng library
find_path(ILANG_INCLUDE_DIR 
    NAMES ilang/ilang++.h
    HINTS /usr/local/include /usr/include
    DOC "ILAng include directory")

find_library(ILANG_LIBRARY
    NAMES ilang
    HINTS /usr/local/lib /usr/lib
    DOC "ILAng library")

if(NOT ILANG_INCLUDE_DIR OR NOT ILANG_LIBRARY)
    message(FATAL_ERROR "ILAng library not found. Please ensure ILAng is properly installed.")
endif()

message(STATUS "Found ILAng include: ${ILANG_INCLUDE_DIR}")
message(STATUS "Found ILAng library: ${ILANG_LIBRARY}")

# Find Z3 theorem prover
find_path(Z3_INCLUDE_DIR
    NAMES z3++.h
    HINTS /usr/local/include /usr/include
    DOC "Z3 include directory")

find_library(Z3_LIBRARY
    NAMES z3
    HINTS /usr/local/lib /usr/lib
    DOC "Z3 library")

if(NOT Z3_INCLUDE_DIR OR NOT Z3_LIBRARY)
    message(FATAL_ERROR "Z3 library not found. Please ensure Z3 is properly installed.")
endif()

message(STATUS "Found Z3 include: ${Z3_INCLUDE_DIR}")
message(STATUS "Found Z3 library: ${Z3_LIBRARY}")

# Include directories
include_directories(${ILANG_INCLUDE_DIR})
include_directories(${Z3_INCLUDE_DIR})
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/src)

# Source files
set(SOURCES
    src/main.cc
)

# Header files (for IDE organization)
set(HEADERS
    src/chisel_ila_fifo.h
    src/chisel_util.h
)

# Create the original executable (legacy)
add_executable(chisel_fifo_bmc src/main.cc ${HEADERS})

# Create the new framework executable (simplified)
add_executable(chisel_verifier src/main_simple.cc ${HEADERS})

# Link libraries for both executables
foreach(target chisel_fifo_bmc chisel_verifier)
    target_link_libraries(${target} 
        ${ILANG_LIBRARY}
        ${Z3_LIBRARY}
        pthread
    )
    
    set_target_properties(${target} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
    )
endforeach()

# Create custom target for Chisel Verilog generation
add_custom_target(generate_verilog
    COMMAND chmod +x ${CMAKE_SOURCE_DIR}/chisel/generate_verilog.sh
    COMMAND cd ${CMAKE_SOURCE_DIR}/chisel && ./generate_verilog.sh
    COMMENT "Generating Verilog from Chisel sources..."
    VERBATIM
)

# Create custom target for running verification with default parameters (legacy)
add_custom_target(verify
    COMMAND ${CMAKE_BINARY_DIR}/chisel_fifo_bmc 20
    DEPENDS chisel_fifo_bmc
    COMMENT "Running legacy Chisel FIFO BMC verification with bound=20..."
    VERBATIM
)

# Create custom target for running framework verification
add_custom_target(verify_framework
    COMMAND ${CMAKE_BINARY_DIR}/chisel_verifier all 20
    DEPENDS chisel_verifier
    COMMENT "Running framework verification for all modules with bound=20..."
    VERBATIM
)

# Create custom target for FIFO-specific verification
add_custom_target(verify_fifo
    COMMAND ${CMAKE_BINARY_DIR}/chisel_verifier ChiselFifoUnprotected 15
    COMMAND ${CMAKE_BINARY_DIR}/chisel_verifier ChiselFifoProtected 15
    DEPENDS chisel_verifier
    COMMENT "Running FIFO verification examples..."
    VERBATIM
)

# Create custom target for all modules
add_custom_target(verify_all_modules
    COMMAND ${CMAKE_BINARY_DIR}/chisel_verifier all 10
    DEPENDS chisel_verifier
    COMMENT "Running all module verification..."
    VERBATIM
)

# Create custom target for running verification with large bound (legacy)
add_custom_target(verify_extensive
    COMMAND ${CMAKE_BINARY_DIR}/chisel_fifo_bmc 50
    DEPENDS chisel_fifo_bmc
    COMMENT "Running extensive legacy FIFO BMC verification with bound=50..."
    VERBATIM
)

# Create custom target for cleaning generated files
add_custom_target(clean_traces
    COMMAND rm -f ${CMAKE_BINARY_DIR}/*.trace
    COMMENT "Cleaning up verification trace files..."
    VERBATIM
)

# Installation rules (optional)
install(TARGETS chisel_fifo_bmc chisel_verifier
    RUNTIME DESTINATION bin
)

# Print build summary
message(STATUS "")
message(STATUS "=== Chisel ILA Verification Framework Build Configuration ===")
message(STATUS "Legacy Executable: chisel_fifo_bmc")
message(STATUS "Framework Executable: chisel_verifier")
message(STATUS "Sources: ${SOURCES}")
message(STATUS "Headers: ${HEADERS}")
message(STATUS "")
message(STATUS "Available targets:")
message(STATUS "  make                  - Build both executables")
message(STATUS "  make verify           - Run legacy FIFO verification (bound=20)")
message(STATUS "  make verify_framework - Run framework verification for all modules")
message(STATUS "  make verify_fifo      - Run FIFO examples with framework")
message(STATUS "  make verify_alu       - Run ALU example with framework")
message(STATUS "  make verify_extensive - Run extensive legacy verification (bound=50)")
message(STATUS "  make clean_traces     - Clean up trace files")
message(STATUS "")
message(STATUS "Framework Usage:")
message(STATUS "  ./chisel_verifier <module> <bound>")
message(STATUS "  ./chisel_verifier ChiselFifoUnprotected 20")
message(STATUS "  ./chisel_verifier all 15")
message(STATUS "===============================================================")
message(STATUS "")