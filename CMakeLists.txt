cmake_minimum_required(VERSION 3.14)
project(FlightPhaseMonitor CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler flags
if(MSVC)
    add_compile_options(/W4 /EHsc)
    # Disable specific MSVC warnings if needed
    add_compile_options(/wd4996)  # Disable deprecation warnings
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Set output directories for Windows
if(MSVC)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_BINARY_DIR}/Release)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_BINARY_DIR}/Debug)
endif()

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/include)

# Source files for the library
set(SOURCES
    src/flight_phase_monitor.cpp
)

# Create library
add_library(flight_phase_lib ${SOURCES})
target_include_directories(flight_phase_lib PUBLIC ${CMAKE_SOURCE_DIR}/include)

# Google Test setup
include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.14.0
)

# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Enable testing
enable_testing()

# Test executables
set(TEST_SOURCES
    tests/test_buffer.cpp
    tests/test_nominal.cpp
    tests/test_boundaries.cpp
    tests/test_faults.cpp
    tests/test_performance.cpp
)

# Create test executable
add_executable(flight_phase_tests ${TEST_SOURCES})
target_link_libraries(flight_phase_tests 
    flight_phase_lib
    GTest::gtest_main
)

# Register tests with CTest
include(GoogleTest)
gtest_discover_tests(flight_phase_tests)

# Custom target for running tests
add_custom_target(run_tests
    COMMAND flight_phase_tests
    DEPENDS flight_phase_tests
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    COMMENT "Running tests..."
)