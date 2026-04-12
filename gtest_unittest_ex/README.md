# efuse Check Unit Test Example

A small C++ example project demonstrating unit testing with Google Test and Google Mock, plus optional gcovr coverage reporting.

## Project structure

- `inc/efuse_check.h` - public `efuse` class interface and mockable virtual methods
- `src/efuse_check.cpp` - `efuse` implementation with read/write/UIN logic
- `test/CMakeLists.txt` - test target configuration, GoogleTest/GoogleMock discovery, and coverage support
- `test/src/efuse_check_test.cpp` - unit tests for `efuse` behavior using `MockEfuse`

## Features

- `efuse_write` and `efuse_read` wrapper methods
- `getUin` and `setUin` higher-level UIN handling
- virtual `custom_efuse_write` and `custom_efuse_read` for dependency injection
- GoogleMock-based tests for success and failure scenarios
- optional coverage generation via `gcovr`

## Prerequisites

Install CMake and a compatible C++ compiler.

On Ubuntu/Debian:
```sh
sudo apt update
sudo apt install cmake build-essential libgtest-dev libgmock-dev
```

For coverage reports, install `gcovr`:
```sh
pip install gcovr
```

## Build the application

From the project root:
```sh
mkdir -p build
cd build
cmake ..
make
```

The executable `ex` is built from `src/efuse_check.cpp`.

## Run the tests

From the `test` directory:
```sh
mkdir -p build
cd build
cmake ..
make
ctest --output-on-failure
```

This builds the `unit_ex` test binary and registers it with CTest.

## Generate coverage reports

Enable coverage when configuring CMake:
```sh
cd test/build
cmake .. -DENABLE_COVERAGE=ON
make
make coverage
```

Coverage output is written to:
- `test/build/coverage/coverage.xml`
- `test/build/coverage/coverage.html`

## Notes

- The tests use GoogleMock to stub `custom_efuse_write` and `custom_efuse_read`.
- The `ENABLE_COVERAGE` option is only effective when the compiler supports `--coverage`.
- If `gcovr` is not installed, the `coverage` target will still exist but report generation will warn and skip.
