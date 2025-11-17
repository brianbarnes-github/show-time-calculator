cmake_minimum_required(VERSION 3.14)
project(ShowTimeCalculator VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Add compiler warnings
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Include directories
include_directories(${PROJECT_SOURCE_DIR}/include)

# Source files
set(DOMAIN_SOURCES
    src/domain/Duration.cpp
    src/domain/AbcSong.cpp
)

set(SERVICE_SOURCES
    src/services/AbcParser.cpp
    src/services/DurationCalculator.cpp
    src/services/ShowTimeCalculator.cpp
)

set(INFRASTRUCTURE_SOURCES
    src/infrastructure/FileAbcRepository.cpp
)

set(UI_SOURCES
    src/ui/ConsoleUI.cpp
)

# Main executable
add_executable(show-time-calculator
    src/main.cpp
    ${DOMAIN_SOURCES}
    ${SERVICE_SOURCES}
    ${INFRASTRUCTURE_SOURCES}
    ${UI_SOURCES}
)

# Link filesystem library for GCC < 9
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND CMAKE_CXX_COMPILER_VERSION VERSION_LESS 9.0)
    target_link_libraries(show-time-calculator stdc++fs)
endif()

# Enable testing
enable_testing()

# Google Test setup
include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG release-1.12.1
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Test executable
set(TEST_SOURCES
    tests/unit/DurationTest.cpp
    tests/unit/AbcParserTest.cpp
    tests/unit/DurationCalculatorTest.cpp
)

add_executable(run-tests
    ${TEST_SOURCES}
    ${DOMAIN_SOURCES}
    ${SERVICE_SOURCES}
    ${INFRASTRUCTURE_SOURCES}
)

target_link_libraries(run-tests
    GTest::gtest_main
    GTest::gmock_main
)

# Link filesystem library for tests too
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND CMAKE_CXX_COMPILER_VERSION VERSION_LESS 9.0)
    target_link_libraries(run-tests stdc++fs)
endif()

include(GoogleTest)
gtest_discover_tests(run-tests)

# Installation
install(TARGETS show-time-calculator DESTINATION bin)
