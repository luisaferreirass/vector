# My Vector - C++ Custom Vector Implementation

This repository contains the support code for the development of the project `sc::vector`, a custom implementation of a dynamic array container (similar to `std::vector`) in C++. The project is designed for educational purposes, encouraging understanding of data structures, iterators, memory management, and unit testing.

The full assignment description can be found [here](docs/projeto_TAD_vector.pdf).

## Project Organization

The repository is organized as follows:

- `include/`: Contains the header file `vector.hpp`, where the `sc::vector` class implementation must be coded.
- `tm/`: Source code for the unit test manager library. **Do not change or delete this folder.**
- `tests/`: Contains the unit test source code for both the vector class and its iterator.
  - `main.cpp`
  - `iterator_tests.cpp`
  - `vector_tests.hpp`
  - `move_semantics_tests.cpp` (optional tests)
- `docs/`: Assignment description and documentation.
- `author.md`: File for authorship information and project progress.
- `CMakeLists.txt`: CMake build script.
- `README.md`: This file.

## How to Compile

This project uses [CMake](https://cmake.org) for building. CMake generates platform-specific build files (Makefile, Xcode, Visual Studio, etc.) from the provided script.

### Out-of-Source Build

CMake supports out-of-source builds, keeping source and build files separate for better organization.

To compile:

```bash
cmake -S . -B build
cmake --build build
```

The executable `run_tests` will be created inside the `build` directory.

#### Compiling Without CMake

To manually compile (from the project root):

```bash
mkdir build
g++ -Wall -std=c++17 -I include -I tm tm/test_manager.cpp tests/main.cpp tests/iterator_tests.cpp -o build/run_tests
```

## Running the Tests

From the root directory, run:

```bash
./build/run_tests
```

## About the Tests

There are two sets of tests:
- **31 tests** for the `sc::vector` class
- **16 tests** for the `sc::vector::iterator` class

All tests start **deactivated** by default. To activate a test, change its indicator from `NO` to `YES` in the relevant test file (`vector_tests.hpp` or `iterator_tests.cpp`):

```cpp
// Test default ctro's size and capacity initial values.
#define DEFAULT_CTRO YES  // Change it to YES to activate the test.
```
