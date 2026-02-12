cmake_minimum_required(VERSION 3.10)
project(VChat VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE SOURCES "src/*.cpp")

# Exclude main.cpp from sources for testing to avoid multiple main() definitions
list(FILTER SOURCES EXCLUDE REGEX "src/main.cpp$")

add_executable(VChat src/main.cpp ${SOURCES})
target_include_directories(VChat PRIVATE include)

# Test executable
add_executable(run_tests tests/test_main.cpp ${SOURCES})
target_include_directories(run_tests PRIVATE include)

# Copy AI responses file to binary directory
file(COPY "${CMAKE_SOURCE_DIR}/ai_responses.txt" DESTINATION "${CMAKE_BINARY_DIR}")
