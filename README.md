# Temperature Converter CLI

A command-line tool for converting temperatures between different units.

## Usage

```bash
./build/temp_converter --from <unit> --to <unit> --value <number>
```

### Supported Units

- **Celsius**: `C`, `celsius`, `CELSIUS`
- **Fahrenheit**: `F`, `fahrenheit`, `FAHRENHEIT`
- **Kelvin**: `K`, `kelvin`, `KELVIN`

### Examples

```bash
# Convert 25 Celsius to Fahrenheit
./build/temp_converter --from C --to F --value 25
# Output: 25 degrees C = 77 degrees F

# Convert 32 Fahrenheit to Celsius
./build/temp_converter --from F --to C --value 32
# Output: 32 degrees F = 0 degrees C

# Convert 273.15 Kelvin to Celsius
./build/temp_converter --from K --to C --value 273.15
# Output: 273.15 degrees K = 0 degrees C

# Using full unit names (case insensitive)
./build/temp_converter --from celsius --to fahrenheit --value 100
# Output: 100 degrees celsius = 212 degrees fahrenheit
```

### Help

```bash
./build/temp_converter --help
```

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

# Build targets
cmake --build build --target clean       # Clean build artifacts
cmake --build build --target rebuild     # Clean + rebuild

# Fresh reconfigure (removes cache, CMake 3.24+)
cmake -S . -B build -G Ninja --fresh     # Reconfigure from scratch
cmake --build build                      # Then build
```

## Testing

The project includes unit tests using Google Test.

### Running Tests

```bash
# Run tests directly
./build/converter_tests

# Or use CTest (CMake's test runner)
ctest --test-dir build --output-on-failure

# Or run as build target
cmake --build build --target test
```

### Test Coverage

The test suite includes:
- Celsius ↔ Fahrenheit conversions
- Celsius ↔ Kelvin conversions
- Fahrenheit ↔ Kelvin conversions (via Celsius)
- Case insensitivity (C/celsius/CELSIUS)
- Same-unit conversions (identity)
- Invalid unit error handling

### Building Without Tests

To skip building tests:

```bash
cmake -S . -B build -G Ninja -DBUILD_TESTING=OFF
cmake --build build
```

## Code Quality Tools

### Formatting (clang-format)

Code is formatted using clang-format with the provided `.clang-format` configuration.

**In Neovim:**
```
<leader>l        # Format current file
```

**Command line:**
```bash
clang-format -i src/*.cpp include/*.h tests/*.cpp
```

### Linting (clang-tidy)

Static analysis can be run during compilation using clang-tidy.

**Enable during build:**
```bash
cmake -S . -B build -G Ninja -DENABLE_CLANG_TIDY=ON
cmake --build build
```

**Disable (default):**
```bash
cmake -S . -B build -G Ninja -DENABLE_CLANG_TIDY=OFF
cmake --build build
```

### Include Analysis (IWYU)

Check for unnecessary or missing includes using include-what-you-use.

**In Neovim:**
```
<Space>ci        # Run IWYU check and show results
```

**Enable during build:**
```bash
cmake -S . -B build -G Ninja -DENABLE_IWYU=ON
cmake --build build
```
