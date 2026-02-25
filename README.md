# QtAppStarter

QtAppStarter is a practical starter repo for building a Qt desktop app in modern C++ with CMake.

The goal is simple: you should be able to clone this, build it, and immediately have a solid base for a real application.

## What You Get

- Qt 6 app structure with widgets, resources, and stylesheet support
- vcpkg-managed third-party dependencies, including Qt itself
- `spdlog` wired into Qt message handling for consistent logging
- `doctest` support through a dedicated test target

## Dependency Setup (vcpkg)

This project uses vcpkg as the single source of truth for third-party libraries.

- Manifest: `External/vcpkg.json`
- Bootstrapping and install flow: `External/build.cmake`
- Overlay triplets: `External/overlay_triplets/*`

On first CMake configure, the project will:
1. Clone vcpkg into `External/vcpkg` if it is missing
2. Bootstrap vcpkg
3. Install dependencies for the detected platform triplet
4. Load the vcpkg toolchain for the rest of the build

## Logging (`spdlog`)

Logging goes through `spdlog`, with Qt message output bridged into a log widget.

- Qt debug/info/warn/critical messages are forwarded to `spdlog`
- File/function context from Qt log messages is included when available
- `Include/NotifySink.h` provides a Qt-aware sink for emitting UI notifications on higher-severity log events (show the log on warning, etc)

## Testing (`doctest`)

Tests are built as a separate executable target:

- App target: `QtAppStarter`
- Test target: `Test` (compiled with `TEST_BUILD=1`)

You can find doctest coverage directly alongside source files (for example in `Source/Benchmark.cpp`, `Source/NumberComboBox.cpp`, and `Source/Resource.cpp`).

## Build and Run

This repo is set up so both VS Code and Qt Creator can use the same CMake workflow.

### VS Code

- `.vscode/tasks.json` includes ready-to-use tasks for building, testing, and static analysis
- `.vscode/extensions.json` recommends C/C++ + clangd + LLDB extensions for a smoother setup
- `.clangd` is configured to use `build/release/compile_commands.json`, so IntelliSense/diagnostics improve after the first release configure

### Qt Creator

- Open the project by selecting `CMakeLists.txt` (or opening the repo folder)
- Use your preferred kit and build directories like `build/release`, `build/debug`, or `build/test`
- Qt Creator runs the same CMake configuration flow, including vcpkg bootstrapping/dependency install on first configure
- User-specific Qt Creator project data is intentionally local and ignored via `.gitignore` (`.qtcreator/` and `*.user`)

### CMake

#### Build

```bash
cmake -S . -B build/release -DCMAKE_BUILD_TYPE=Release
cmake --build build/release -j
```

#### Run

- macOS: `./build/release/QtAppStarter.app/Contents/MacOS/QtAppStarter`
- Linux: `./build/release/QtAppStarter`
- Windows: `build/release/QtAppStarter.exe`

#### Run Tests

```bash
cmake -S . -B build/test
cmake --build build/test --target Test -j
./build/test/Test
```
