# RainMachine

A C++20 command-line application for decoding calibration documents and extracting geographical coordinates from encoded map data.

The application provides two processing modes: `calibration` and `map`.

Several edge cases are not explicitly covered by the original specification. To address these ambiguities, the application provides command-line options that allow different interpretations of the requirements without modifying the source code.

## Requirements

- CMake 3.16 or later
- A C++ compiler with C++20 support
- Git
- Internet access during the initial CMake configuration to download GoogleTest

GoogleTest v1.15.2 is automatically downloaded and configured using CMake's `FetchContent` module. No manual GoogleTest installation is required.

## Building

From the project root directory, configure and build the project:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

The build produces two executable targets:

| Target | Description |
|---|---|
| `RainMachine` | Main command-line application. |
| `RainMachine_test` | GoogleTest-based unit test executable. |

For a debug build, use:

```bash
cmake -S . -B build-debug -DCMAKE_BUILD_TYPE=Debug
cmake --build build-debug --parallel
```

## Running Tests

The project uses GoogleTest for unit testing and CTest for test execution. Individual test cases are automatically registered with CTest using `gtest_discover_tests()`.

To run all tests:

```bash
cd build
ctest --output-on-failure
```

Alternatively, the test executable can be run directly from the project root:

```bash
./build/RainMachine_test
```

To run a specific group of tests, use GoogleTest's filtering mechanism:

```bash
./build/RainMachine_test --gtest_filter="*Calibration*"
```

Unit tests cover the following components:

- `CalibrationLex`
- `CalibrationParser`
- `MapLex`
- `MapParser`
- `TextProcess`

## Installation

The application can optionally be installed using CMake:

```bash
cmake --install build --prefix /usr/local
```

Depending on the destination directory, elevated privileges may be required.

For a local installation without elevated privileges:

```bash
cmake --install build --prefix "$HOME/.local"
```

Installation paths follow the conventions provided by CMake's `GNUInstallDirs` module. Only the main application is installed; the test executable is not included.

## Usage

```text
RainMachine <cmd> <file> <opts>
```

### General options

| Option | Description |
|---|---|
| `--help`, `-h` | Display usage information. |
| `-verbose` | Display the original input lines during processing. |

### Available commands

| Command | Description |
|---|---|
| `calibration` | Decode calibration values and calculate their sum. |
| `map` | Extract geographical coordinates from encoded map data. |

## Decoding the calibration document

The calibration decoder identifies the first and last digits in each input line and combines them into a two-digit calibration value.

Digits can be represented either numerically or as spelled-out English words.

The final result is the sum of all valid calibration values.

### Command-specific options

| Option | Description |
|---|---|
| `-zero` | Accept zero as a valid digit (`0` or `zero`). |
| `-overlap` | Allow overlapping digit patterns and reuse a single digit as both the first and last digit. |

### Specification ambiguities

The following cases are not explicitly addressed by the original specification:

- **Zero handling:** Is zero (`0` or `zero`) considered a valid digit?
- **Overlapping matches:** Can digit patterns share characters? For example, should `twone` be decoded as `21`?
- **Single-digit input:** If a line contains only one valid digit, such as `one`, should it be interpreted as `11` or considered invalid?

The `-zero` and `-overlap` options allow these interpretations to be configured at runtime.

By default, zero is not accepted, overlapping matches are disabled, and a single digit cannot be reused.

### Examples

| Input | Default behaviour | With `-overlap` |
|---|---:|---:|
| `nine1two` | 92 | 92 |
| `abcone2threexyz` | 13 | 13 |
| `twone` | Invalid | 21 |
| `one` | Invalid | 11 |
| `7` | Invalid | 77 |

Process the supplied calibration document:

```bash
./build/RainMachine calibration data/calibration.txt
```

Enable overlapping matches and display the original input lines:

```bash
./build/RainMachine calibration data/calibration.txt -overlap -verbose
```

Enable all supported calibration decoding options:

```bash
./build/RainMachine calibration data/calibration.txt -zero -overlap -verbose
```

## Decoding Map: "Finding the drought spots"

The map decoder extracts geographical coordinate pairs from input lines containing encoded data.

Each coordinate component consists of four digits representing degrees and minutes. A valid symbol must be located immediately before or after the four-digit sequence.

Both coordinate components must appear on the same input line.

### Rain Machine Coverage: "Saving the vineyards"

In addition to extracting geographical coordinates, the application determines whether each identified region is within the operational range of the rain machine.

The calculation follows the simplified geographical model defined in the specification:

- Rain machine location: Rome (41°53', 12°28').
- Operational range: 2000 km.
- One degree corresponds to 111 km along both geographical axes.

All coordinates are converted to arcminutes, and the distance comparison is performed entirely using 64-bit integer arithmetic. This eliminates the need for floating-point calculations and square root operations.

Coordinates within the operational range are marked with `<In range>` in the output.

### Command-specific options

| Option | Description |
|---|---|
| `-overlap` | Allow a single symbol between two coordinate components to validate both. |
| `-overflow` | Allow minute values greater than 59 and normalize them into degrees and minutes. |

### Specification ambiguities

The following cases are not explicitly addressed by the original specification:

- **Shared symbols:** Can a single symbol between two coordinate components validate both? For example, `4157*1114`.
- **Multiple coordinates:** If a line contains more than two valid coordinate components, should the entire line be rejected, or should only the first two components be used? **Current implementation accepts lines with exactly two coordinates**
- **Symbol definition:** The specification explicitly excludes dots but does not define the complete set of valid symbols. This implementation treats any character other than a digit or a dot as a valid symbol. Consequently, whitespace is also considered a valid symbol.
- **Minute overflow:** The supplied `map.txt` file contains a coordinate component with a minute value greater than 59 (`4566=`). The specification does not define whether such values should be rejected or normalized.

Shared symbols and minute overflow are disabled by default. They can be enabled independently using the corresponding command-line options.

When minute overflow is enabled, values are normalized as follows:

```text
45° 66' → 46° 06'
```

### Examples

| Input | Required option | Decoded coordinate pair |
|---|---|---|
| `*4157..%1114..` | None | 41°57', 11°14' |
| `.4517+..1617*.` | None | 45°17', 16°17' |
| `.4157%1114..` | `-overlap` | 41°57', 11°14' |
| `.4566=..1617*.` | `-overflow` | 46°06', 16°17' |

Process the supplied map document:

```bash
./build/RainMachine map data/map.txt
```

Allow shared symbols and minute overflow:

```bash
./build/RainMachine map data/map.txt -overlap -overflow
```

Enable verbose output:

```bash
./build/RainMachine map data/map.txt -overlap -overflow -verbose
```

## Input Data

The `data/` directory contains the input files supplied with the original assignment.

```text
data/
├── calibration.txt
└── map.txt
```

Both processing modes accept an arbitrary input file through the command-line interface, allowing custom datasets and additional edge cases to be tested.

## Project Structure

```text
RainMachine/
├── CMakeLists.txt
├── README.md
├── main.cpp
├── CalibrationLex.h
├── CalibrationLex.cpp
├── CalibrationParser.h
├── CalibrationParser.cpp
├── MapLex.h
├── MapLex.cpp
├── MapParser.h
├── MapParser.cpp
├── TextProcess.h
├── TextProcess.cpp
├── data/
│   ├── calibration.txt
│   └── map.txt
└── tests/
    ├── CalibrationLex_test.cpp
    ├── CalibrationParser_test.cpp
    ├── MapLex_test.cpp
    ├── MapParser_test.cpp
    └── TextProcess_test.cpp
```

## Design Considerations

The implementation follows a configurable approach to specification ambiguities rather than hard-coding a single interpretation of undocumented behaviour.

The default configuration follows a restrictive interpretation of the requirements. Optional behaviours can be enabled independently through command-line arguments, allowing alternative interpretations to be evaluated without recompiling the application.
