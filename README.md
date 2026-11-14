# 🔢 Vector - Custom Vector Implementation in C++

## 📝 About the project

Custom implementation of a dynamic array container (`sc::vector`) in **C++**, similar to the STL's `std::vector`. The project was developed for educational purposes as part of the **Programming I — DIM0176** course (UFRN), focusing on data structures, iterators, memory management and unit testing.

Great for learning:
- Dynamic data structures
- Memory management in C++
- Iterator implementation
- Template programming
- Move semantics
- Unit testing
- The CMake build system

## 👥 Contributors

- [Luisa Ferreira](https://github.com/luisaferreirass)
- [Tiago Rodrigues](https://github.com/tiago-rodrigues1)

**Project developed for the Programming I — DIM0176 course (UFRN)**

## 🚀 Implemented Features

- ✅ **Constructors**: Default, with size, with initializer list, copy
- ✅ **Iterators**: begin, end, rbegin, rend
- ✅ **Capacity**: size, capacity, empty, reserve, shrink_to_fit
- ✅ **Element access**: operator[], at, front, back, data
- ✅ **Modifiers**: push_back, pop_back, insert, erase, clear, assign
- ✅ **Move Semantics**: Move constructor and move assignment operator
- ✅ **Operators**: Comparison (==, !=, <, >, <=, >=)

## 📁 Project Layout
```
my-vector/
├── include/
│   └── vector.hpp              # sc::vector class implementation
├── tm/
│   └── test_manager.cpp        # Test manager library (DO NOT MODIFY)
├── tests/
│   ├── main.cpp                # Main test file
│   ├── iterator_tests.cpp      # Iterator tests
│   ├── vector_tests.hpp        # vector class tests
│   └── move_semantics_tests.cpp # Move semantics tests (optional)
├── docs/
│   └── projeto_TAD_vector.pdf  # Full project description
├── CMakeLists.txt              # CMake build script
├── author.md                   # Authorship information
└── README.md
```

## ⚙️ How to Build

This project uses [CMake](https://cmake.org) to build. CMake generates platform-specific build files (Makefile, Xcode, Visual Studio, etc.) from the provided script.

### Out-of-Source Build (Recommended)

CMake supports out-of-source builds, keeping source and build files separate for better organization.
```bash
# Generate build files
cmake -S . -B build

# Build the project
cmake --build build
```

The `run_tests` executable will be created inside the `build/` directory.

### Manual Build (Without CMake)

To build manually from the project root:
```bash
# Create the build directory
mkdir build

# Compile with g++
g++ -Wall -std=c++17 -I include -I tm tm/test_manager.cpp tests/main.cpp tests/iterator_tests.cpp -o build/run_tests
```

## 🧪 Running the Tests

From the root directory, run:
```bash
./build/run_tests
```

## 📊 About the Tests

The project has two test suites:

- **31 tests** for the `sc::vector` class
- **16 tests** for the `sc::vector::iterator` class

### Enabling the Tests

All tests are **disabled** by default. To enable a test, change its flag from `NO` to `YES` in the relevant test file (`vector_tests.hpp` or `iterator_tests.cpp`):
```cpp
// Tests the initial size and capacity values of the default constructor
#define DEFAULT_CTRO YES  // Change to YES to enable the test
```


## 🛠️ Technical Requirements

- **C++17** or later
- **CMake 3.10** or later (for CMake builds)
- **g++** or another C++17-compatible compiler

## 📖 Documentation

The full project description can be found in [`docs/projeto_TAD_vector.pdf`](docs/projeto_TAD_vector.pdf) (in Portuguese).

## 🎯 Learning Goals

This project aims to build an understanding of:

1. **Memory Management**
   - Dynamic allocation and deallocation
   - Reallocation and data copying
   - Preventing memory leaks

2. **Iterators**
   - Implementing custom iterators
   - Iterator operators
   - Reverse iterators

3. **Move Semantics**
   - Move constructors
   - Move assignment operators
   - Performance optimization

4. **Unit Testing**
   - Test-driven development
   - Feature validation
   - Edge cases

## 🤝 Contributing

This is an academic project. For suggestions or improvements, please contact the contributors.

## 📄 License

This project was developed for educational purposes as part of the Programming I — DIM0176 course (UFRN).

## 👨‍💻 Authors

Developed by [Luisa Ferreira](https://github.com/luisaferreirass) and [Tiago Rodrigues](https://github.com/tiago-rodrigues1)
