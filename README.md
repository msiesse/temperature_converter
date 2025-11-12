# Temperature Converter CLI

A command-line tool for converting temperatures between different units.

## Build Instructions

### Prerequisites
- CMake (>= 3.20)
- Ninja build system
- C++17 compatible compiler

### Building

```bash
# Configure the project
cmake -S . -B build -G Ninja

# Build
cmake --build build

# Run
./build/temp_converter
```

### Development

```bash
# Reconfigure (if CMakeLists.txt changes)
cmake -S . -B build -G Ninja

# Rebuild after code changes
cmake --build build

# Custom build targets
cmake --build build --target clean-all   # Clean artifacts, keep CMake cache
cmake --build build --target rebuild     # Clean + rebuild

# Fresh reconfigure (removes cache, CMake 3.24+)
cmake -S . -B build -G Ninja --fresh     # Reconfigure from scratch
cmake --build build                      # Then build
```
