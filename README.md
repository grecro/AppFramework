# AppFramework

A modern starter framework for building desktop Qt applications with CMake and vcpkg.

This repository is designed as a practical foundation for real apps, not just a toy sample:
- Qt 6 UI application structure with resources and styling
- vcpkg-managed third-party dependencies (including Qt itself)
- `spdlog`-based logging integration
- `doctest`-based unit tests built into a dedicated test target

## Tech Stack

- CMake
- `Qt6`
- `vcpkg` for dependency management
- `spdlog` for logging
- `doctest` for testing

## Dependency Management (vcpkg)

All third-party libraries are managed through vcpkg, including Qt.

- Manifest: `External/vcpkg.json`
- Bootstrap + install logic: `External/build.cmake`
- Custom triplets: `External/overlay_triplets/*`

On first configure, CMake will:
1. Clone `vcpkg` into `External/vcpkg` (if missing)
2. Bootstrap vcpkg
3. Install declared dependencies for the detected OS/architecture triplet
4. Load the vcpkg CMake toolchain

This keeps setup reproducible and local to the repo.

## Logging (`spdlog`)

Logging is routed through `spdlog`, and Qt message output is bridged into the logger from `Source/main.cpp`.

- Qt message handler forwards messages to `spdlog`
- Error/critical output is captured in both app and test flows
- A custom Qt-aware sink (`Include/NotifySink.h`) is available for UI notifications on higher-severity logs

## Testing (`doctest`)

Tests are written with `doctest` and built via a separate executable target:

- App target: `AppFramework`
- Test target: `Test` (compiled with `TEST_BUILD=1`)

`doctest` test cases are colocated with source files (for example in `Source/Benchmark.cpp`, `Source/NumberComboBox.cpp`, and `Source/Resource.cpp`).
