cmake_minimum_required(VERSION 3.20)
project(temperature_converter VERSION 1.0.0 LANGUAGES CXX)

# Export compile commands for LSP (clangd)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Fetch CLI11 for argument parsing
include(FetchContent)
FetchContent_Declare(
    cli11
    GIT_REPOSITORY https://github.com/CLIUtils/CLI11.git
    GIT_TAG v2.6.1
)
FetchContent_MakeAvailable(cli11)

# Compiler warnings
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Source files
set(SOURCES
    src/main.cpp
    src/converter.cpp
)

# Create executable
add_executable(temp_converter ${SOURCES})

# Include directories
target_include_directories(temp_converter PRIVATE include)

# Link CLI11
target_link_libraries(temp_converter PRIVATE CLI11::CLI11)

# Find include-what-you-use
find_program(IWYU_PATH NAMES include-what-you-use iwyu)

if(IWYU_PATH)
    message(STATUS "Found include-what-you-use: ${IWYU_PATH}")

    # Option to enable IWYU checking (off by default)
    option(ENABLE_IWYU "Run include-what-you-use during compilation" OFF)

    if(ENABLE_IWYU)
        set_property(TARGET temp_converter PROPERTY CXX_INCLUDE_WHAT_YOU_USE ${IWYU_PATH})
        message(STATUS "IWYU enabled for temp_converter")
    endif()
else()
    message(STATUS "include-what-you-use not found")
endif()

# Find clang-tidy
find_program(CLANG_TIDY_PATH NAMES clang-tidy)

if(CLANG_TIDY_PATH)
    message(STATUS "Found clang-tidy: ${CLANG_TIDY_PATH}")

    # Option to enable clang-tidy checking (off by default)
    option(ENABLE_CLANG_TIDY "Run clang-tidy during compilation" OFF)

    if(ENABLE_CLANG_TIDY)
        set_property(TARGET temp_converter PROPERTY CXX_CLANG_TIDY ${CLANG_TIDY_PATH})
        message(STATUS "clang-tidy enabled for temp_converter")
    endif()
else()
    message(STATUS "clang-tidy not found")
endif()

# Testing setup
option(BUILD_TESTING "Build tests" ON)

if(BUILD_TESTING)
    # Fetch Google Test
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

    # Create test executable
    add_executable(converter_tests
        tests/converter_test.cpp
        src/converter.cpp
    )

    # Link test executable with Google Test and include directories
    target_link_libraries(converter_tests
        PRIVATE
        GTest::gtest_main
    )

    target_include_directories(converter_tests PRIVATE include)

    # Discover tests for CTest
    include(GoogleTest)
    gtest_discover_tests(converter_tests)
endif()

# Custom targets for convenient build management
# Rebuild target (clean + build)
add_custom_target(rebuild
    COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR} --target clean
    COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR}
    COMMENT "Rebuilding project..."
)
