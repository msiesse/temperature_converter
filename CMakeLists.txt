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

# Custom targets for convenient build management
# Rebuild target (clean + build)
add_custom_target(rebuild
    COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR} --target clean
    COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR}
    COMMENT "Rebuilding project..."
)
