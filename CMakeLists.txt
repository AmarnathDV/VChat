cmake_minimum_required(VERSION 3.10)
project(VChat VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenSSL REQUIRED)
find_package(nlohmann_json 3.2.0 REQUIRED)

file(GLOB_RECURSE SOURCES "src/*.cpp")

# Exclude main.cpp from sources for testing to avoid multiple main() definitions
list(FILTER SOURCES EXCLUDE REGEX "src/main.cpp$")

add_executable(VChat src/main.cpp ${SOURCES})
target_include_directories(VChat PRIVATE include)
target_link_libraries(VChat PRIVATE OpenSSL::SSL OpenSSL::Crypto nlohmann_json::nlohmann_json)

# Test executable
add_executable(run_tests tests/test_main.cpp ${SOURCES})
target_include_directories(run_tests PRIVATE include)
target_link_libraries(run_tests PRIVATE OpenSSL::SSL OpenSSL::Crypto nlohmann_json::nlohmann_json)
