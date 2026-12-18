# SALD

OpenGL wrapper / engine. Created mostly for learning and prototyping purposes.

## Examples

*   [**SALD-Sandbox3D**](https://github.com/mayuso/SALD-Sandbox3D) - A 3D sandbox project.
*   [**SALD-Breakout**](https://github.com/mayuso/SALD-Breakout) - A 2D breakout game.

## Usage

### Build from source

Ensure you have CMake and a C++ compiler installed.

**1. Clone the repository**

```bash
git clone https://github.com/mayuso/SALD.git --recursive
cd SALD
```

**2. Build and Run (Debug)**

For quick testing or development:

```bash
mkdir build
cd build
cmake ..
cmake --build . --parallel
```

### Install Build

To create an optimized build:

```bash
mkdir build
cd build
cmake -DCMAKE_BUILD_TYPE=Release ..
cmake --build . --config Release --parallel
cmake --install . --config Release
```

This fills `install/` (pass `--prefix <dir>` to `cmake --install` to put it elsewhere) with `include/` and `lib/`: SALD's static libraries (`sald` and `sald3d`) and headers, plus the dependency libraries and headers they need. Each `v*` tag publishes the same folder as a release zip for Windows and Linux.

To build against it, add `include/` to the include path, link every library in `lib/` (on Linux in this order: `-lsald3d -lsald -lassimp -lglfw3 -lglad -lspdlog -lglm -lz`, the last one the system zlib; a 2D app needs neither `-lsald3d`, `-lassimp` nor `-lz`), compile as C++20 and define `SALD_API=` and `SPDLOG_COMPILED_LIB`. With MSVC, also compile with `/utf-8` (spdlog's bundled fmt requires it) and use the same runtime as the release build (the default, `/MD`).

### 2D or 3D

| | CMake target | Header |
|---|---|---|
| Core and 2D | `sald` | `sald.h` |
| 3D (includes the above) | `sald3d` | `sald3d.h` |

A 2D project that adds SALD with `add_subdirectory` can skip the 3D dependencies (assimp and EnTT) altogether:

```cmake
set(SALD_BUILD_3D OFF)
add_subdirectory(vendor/sald)
target_link_libraries(my-game PRIVATE sald)
```

### Other useful commands (mainly for me)

```bash
# Update submodules
git submodule update --remote --recursive
```


## FAQ

**Can you use SALD for your own projects?**
Sure.

**Should you use it?**
Probably not. This is a tiny project and other engines do everything SALD does, but better, and even more.
I'd personally recommend Godot: [Website](https://godotengine.org/), [Repository](https://github.com/godotengine/godot).
