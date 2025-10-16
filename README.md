# Conan CMake Template


A minimal CMake project template using Conan for dependency management.


## Prerequisites

- A C++ compiler (e.g., GCC, Clang, MSVC)
- [CMake](https://cmake.org/download/): Build system generator
- [Conan](https://conan.io/downloads): C/C++ package manager


## Usage

1. Configure and build project with CMake:
```bash
cmake -B build && cmake --build build  # Debug build
cmake -B build && cmake --build build --config Release  # Release build
```

2. Run the executable (change `demo` to actual target name):
```bash
./build/Debug/demo.exe  # On Windows (Debug build)
./build/Debug/demo      # On Linux/Mac (Debug build)
```


## Notes

1. Modify [`conanfile.txt`](./conanfile.txt) to add or change dependencies. You can search for packages on [Conan Center](https://conan.io/center/):
```txt
[requires]
zlib/1.3.1

[generators]
CMakeDeps
CMakeToolchain
```


2. Modify [`CMakeLists.txt`](./CMakeLists.txt) to change project settings, add source files, or define new targets:
```cmake
# find package
find_package(ZLIB REQUIRED)

# Link libraries
target_link_libraries(${targetname} ZLIB::ZLIB)

```

