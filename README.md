# Random Item Generator

A terminal-based utility application built with C++20, [FTXUI](https://github.com/ArthurSonzogni/FTXUI), and dependency management using [Conan 2](https://conan.io/).

---

## Prerequisites

Before building this project, make sure you have the following installed on your system:

- **C++20 Compliant Compiler** (any recent MSVC, GCC 11+, or Clang 13+)
- **CMake** (v3.20 or higher)
- **Conan** (v2.x package manager)
- **Ninja** (required — the presets use it; also enables LSP diagnostics via compilation databases)

> **Note:** On Windows, run the configure/build commands from the
> **x64 Native Tools Command Prompt for VS** (the plain "Developer Command
> Prompt" targets x86 and will fail to link) so Ninja can find `cl.exe` and
> the Windows SDK.

---

## Setup & Build Instructions

This project is configured to **automatically run Conan to install all dependencies** during the CMake configuration step. This means you do not need to run Conan manually!

We highly recommend using **CMake Presets** as they handle dependency retrieval and per-platform configuration for you.

---

### Recommended: CMake Presets

This is the most reliable way to configure and build the project. The presets
are portable: they contain no machine-specific paths and work on any platform.
On Windows they rely on the x64 Native Tools Command Prompt to expose `cl.exe`,
`rc.exe` and the Windows SDK (see the note above); on Linux/macOS no special
shell is required.

#### 1. Windows (from the x64 Native Tools Command Prompt for VS)
```bash
# Configure the project (this automatically triggers 'conan install')
cmake --preset windows-debug

# Build the project (uses all CPU cores)
cmake --build --preset build-windows-debug

# Clean rebuild
cmake --build --preset build-windows-debug-clean

# Run the executable
./build/windows-debug/Debug/dsvh.exe
```

> **Tip:** All build presets include `"jobs": 0` which uses all available CPU cores for faster builds. Test presets include `"stopOnFailure": true` — ctest stops on the first failing test.

#### 2. Linux / macOS (from any terminal)
```bash
# Configure the project (this automatically triggers 'conan install')
cmake --preset linux-debug   # or macos-debug

# Build the project
cmake --build --preset build-linux-debug   # or build-macos-debug

# Run the executable
./build/linux-debug/dsvh   # or macos-debug
```

---

### Alternative A: Standard CMake & Ninja (x64 Native Tools Command Prompt required on Windows)

If you prefer to configure manually or are not using presets, you can run standard CMake commands.

*Note: On Windows, you **must** execute these commands inside the **x64 Native Tools Command Prompt for VS 2026** so that CMake can find the Windows SDK tools (like `rc.exe` and `mt.exe`) and libraries.*

```bash
# 1. Configure CMake with Ninja
# CMake will automatically run 'conan install' for you during this step!
cmake -G Ninja -B build -S . -DCMAKE_BUILD_TYPE=Debug

# 2. Build using Ninja
cmake --build build

# 3. Run the executable
./build/dsvh.exe
```

---

### Alternative B: Visual Studio Generator (Windows only)

If you prefer building with Visual Studio's MSBuild rather than Ninja:

```bash
# 1. Configure CMake using default VS Generator
# CMake will automatically run 'conan install' for you during this step!
cmake -B build -S .

# 2. Build using MSBuild
cmake --build build --config Debug

# 3. Run the executable
./build/Debug/dsvh.exe
```

---

## Running Tests

Tests are built by default (`BUILD_TESTS=ON`). They use [Google Test](https://github.com/google/googletest) and are discovered automatically via CTest.

All test presets are configured with:
- `outputOnFailure: true` — prints test output on failure
- `noTestsAction: "error"` — fails if no tests are found (catches misconfiguration)
- `stopOnFailure: true` — stops on the first failing test

### With CMake Presets

```bash
# Build all targets (including tests)
cmake --build --preset build-windows-debug

# Run the tests
ctest --preset test-windows-debug
```

### With standard CMake

```bash
# Build everything (Debug config includes tests)
cmake --build build --config Debug

# Run the tests
ctest --test-dir build -C Debug --output-on-failure
```

### Disabling tests

To configure without tests, pass `-DBUILD_TESTS=OFF`:

```bash
cmake -B build -S . -DBUILD_TESTS=OFF
```

---

## Static Analysis (clang-tidy)

The project ships a `.clang-tidy` configuration at the repo root with a
balanced check set: `bugprone-*`, `modernize-*`, `readability-*`,
`performance-*`, `portability-*`, `misc-*` and `clang-analyzer-*`.
Clang-tidy is **opt-in**: normal builds never run it.

### Prerequisites

- **clang-tidy** on your `PATH`. On Windows you can get it either via the
  Visual Studio Installer (component **"C++ Clang tools for Windows"**) or
  with `winget install LLVM.LLVM`. If it is missing, configuring a
  `*-tidy` preset fails with instructions.

### Running clang-tidy

```bash
# Configure the tidy preset (inherits windows-debug and turns the checks on)
cmake --preset windows-tidy          # also linux-tidy / macos-tidy

# Build — clang-tidy runs on every source/header of every target
cmake --build --preset build-windows-tidy
```

### Policy

- **Any finding fails the build** (`-warnings-as-errors=*`). Tidy builds are
  expected to end clean.
- The check set and its denylist (with rationale) live in `.clang-tidy` at
  the repo root. Suppression uses `// NOLINTBEGIN(...)` / `// NOLINTEND(...)`
  blocks and is reserved for a small set of sanctioned cases (plain-old-data
  preset structs, and gtest test files). Never blanket-suppress a whole file
  or check without updating the `.clang-tidy` rationale first.
- Third-party headers (conan / FTXUI / nlohmann_json / GoogleTest) are never
  diagnosed.

---

## Customizing for your machine

`CMakePresets.json` is committed and fully portable — it has no machine-specific
paths, so it works on any machine as-is. On Windows, run the build from a
**x64 Native Tools Command Prompt for VS**; no
customization is needed.

If you need machine-specific settings, add your own presets in a gitignored
**`CMakeUserPresets.json`**. A preset there can `inherits` a shared preset, but
must use a **new name** — reusing a name from `CMakePresets.json` is an error:

```json
{
  "version": 10,
  "configurePresets": [
    {
      "name": "windows-debug-local",
      "inherits": "windows-debug",
      "cacheVariables": {
        "CMAKE_CXX_COMPILER": "C:/path/to/cl.exe"
      }
    }
  ]
}
```

Then configure with `cmake --preset windows-debug-local`.

---

## Manual dependency installation (Fallback/Troubleshooting)

If the automatic `conan install` during CMake configuration fails or if you want to run it manually, you can run:

```bash
conan install . -s build_type=Debug -s compiler.cppstd=20 -c tools.cmake.cmaketoolchain:user_presets=False --build=missing -of build
```

Then rerun the `cmake` configure command.

---

## Editor & IDE Auto-complete (LSP) Support

This project contains a `.clangd` configuration file at the root which expects the compile commands database in `build/windows-debug`.

If you configure using the recommended **CMake Presets** method, CMake writes out `build/windows-debug/compile_commands.json` automatically. Your editor's language server (like `clangd` or Zed's built-in LSP) will parse this and fully resolve external dependency headers like `<ftxui/dom/elements.hpp>`.

*Note: You may need to restart your editor's language server (or restart your editor) after the first preset configuration/build for it to reload the database.*

---

## Troubleshooting

### Q: `cmake --preset windows-debug` fails to find the MSVC compiler

The Windows preset relies on an MSVC environment, so run the command from a
**x64 Native Tools Command Prompt for VS**. If
you still need a custom compiler location, see
[Customizing for your machine](#customizing-for-your-machine).

### Q: Why does CMake complain about missing `"Findftxui.cmake"`?

If you deleted the `build` directory or cleared it, CMake has no knowledge of where Conan stored the libraries.
Simply re-run the Conan installation command to regenerate the integration files in the build folder:

```bash
conan install . -s build_type=Debug -s compiler.cppstd=20 -c tools.cmake.cmaketoolchain:user_presets=False --build=missing -of build
```

Then, rerun the CMake configuration step.
