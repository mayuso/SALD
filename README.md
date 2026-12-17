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

This fills `install/` (pass `--prefix <dir>` to `cmake --install` to put it elsewhere) with `include/` and `lib/`: SALD's static library and headers, plus the dependency libraries and headers they need. Each `v*` tag publishes the same folder as a release zip for Windows and Linux.

To build against it, add `include/` to the include path, link every library in `lib/` (on Linux in this order: `-lsald -lassimp -lglfw3 -lglad -lspdlog -lglm -lz`, the last one the system zlib), compile as C++20 and define `SALD_API=` and `SPDLOG_COMPILED_LIB`. With MSVC, also compile with `/utf-8` (spdlog's bundled fmt requires it) and use the same runtime as the release build (the default, `/MD`).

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
