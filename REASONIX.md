# REASONIX.md — Random Item Generator (dsvh)

## Stack
- **Language:** C++20 (required — the CMakeLists enforces it)
- **Build system:** CMake 3.20+
- **Package manager:** Conan 2 (auto-invoked by CMake configure)
- **UI framework:** FTXUI 5.0.0 (screen + dom + component + event)
- **JSON:** nlohmann_json 3.12.0
- **Crypto:** OpenSSL 3.5.9 (SHA-256 signing of item JSON envelopes)
- **Test framework:** Google Test 1.17.0, discovered via CTest
- **Recommended generator:** Ninja (single-config on Linux/macOS; Ninja Multi-Config on Windows)

## Layout

CMake target tree (root `CMakeLists.txt` adds them in dependency order):
- `src/core/` — core libraries, aggregated into the `core` INTERFACE target:
  - `uuid` (`uuid::uuid`) — STATIC; non-copyable UUID wrapper
  - `item_generator` (`item_generator::item_generator`) — STATIC; the item domain
    - `item_data_types` (`item_data_types::item_data_types`) — INTERFACE; Rarity / Type / Status / DamageType enums + string converters
    - `item_preset` (`item_preset::item_preset`) — INTERFACE; Base/Armor/Weapon preset databases
- `src/ui/` — `ui` INTERFACE placeholder (no sources yet)
- `src/main.cc` — entry point; links `ftxui::*`, `nlohmann_json`, `item_generator`

Item domain (`src/core/item_generator/`):
- `interface_item.h` — `InterfaceItem` abstract interface (getters, `isValid` / `isEquivalent` / `isEqual`, protected setters)
- `base_item.{h,cc}` — `BaseItem` (UUID, name, description, weight, rarity, type, status, owner); non-copyable, movable
- `armor_item.{h,cc}` / `weapon_item.{h,cc}` — `ArmorItem` (damage resistance) and `WeaponItem` (damage + range)
- `item_builder_base.h` — `ItemBuilderBase<TItem, Derived>` CRTP base holding the shared fluent setters + `build()`
- `item_builder.{h,cc}`, `armor_item_builder.{h,cc}`, `weapon_item_builder.{h,cc}` — concrete builders (inherit the CRTP base; JSON `fromJson` uses the shared helpers)
- `item.h` — type-erased `Item` (`std::variant<BaseItem, ArmorItem, WeaponItem>`) + `ItemKind` enum
- `item_factory.{h,cc}` — `ItemFactory` random generator (kind/rarity filters, weighted rarity selection)
- `item_serialization.{h,cc}` — JSON sign/verify (SHA-256), `parseCommonFields`, `readJsonFile`
- `item_data_types/` — `item_rarity.h` (Rarity + `kAllRarities` + `rarityWeight()`), `item_type.h`, `item_status.h`, `item_damage_type.h`
- `item_preset/` — `base_preset.h`, `armor_preset.h`, `weapon_preset.h` (constexpr preset registries + `get*Preset()`)

Tests:
- Colocated with source: `src/core/item_generator/test/` (`*_test.cc`, discovered via `gtest_discover_tests`)
- `src/core/item_generator/test/data/` — JSON fixtures for serialization tests
- `tests/` — top-level integration tests (placeholder)

- `CMakePresets.json` — configure / build / test presets per OS
- `conanfile.txt` — `[requires]` + `[generators]` for CMakeDeps / CMakeToolchain
- `.clang-format` — Allman brace style, 80 cols, 2-space indent, `SortIncludes: true`
- `.clang-tidy` — balanced check set (see Static analysis below)
- `.clangd` — expects `compile_commands.json` at `build/windows-debug/`

## Static analysis (clang-tidy)

clang-tidy is a first-class part of the workflow: it runs during compilation
under the `*-tidy` presets and any finding fails the build.

- **Enabled checks** (`.clang-tidy` `Checks:`): `bugprone-*`, `modernize-*`,
  `readability-*`, `performance-*`, `portability-*`, `misc-*`, `clang-analyzer-*`.
- **Scope:** `HeaderFilterRegex: 'src/.*'` + `SystemHeaders: false` — only project
  headers are diagnosed; Conan / FTXUI / nlohmann_json / GTest / OpenSSL headers
  are never checked.
- **Check options:** `modernize-use-default-member-init.UseAssignment: true` —
  default member initializers use the assignment form (`= value`).
- **Wiring** (`CMakeLists.txt`): `CMAKE_CXX_CLANG_TIDY` runs in place of the
  compiler driver with `--config-file=${CMAKE_SOURCE_DIR}/.clang-tidy` and
  `-warnings-as-errors=*`. Under MSVC it forwards `-Xclang -fcxx-exceptions`,
  because clang-cl otherwise rejects `-fcxx-exceptions` and that unknown-argument
  noise would fail the build.
- **Presets:** `windows-tidy` / `linux-tidy` / `macos-tidy` inherit the
  corresponding debug preset and set `ENABLE_CLANG_TIDY=ON`. Tidy builds must
  end clean (no warnings).
- **NOLINT policy:** suppression uses `// NOLINTBEGIN(check1, check2)` /
  `// NOLINTEND(check1, check2)` blocks whose parenthetical names the
  suppressed check(s). It is reserved for a small set of sanctioned cases,
  each justified by a nearby comment:
  - `misc-non-private-member-variables-in-classes` — plain-old-data (POD)
    preset structs whose public data members are intentional.
  - `modernize-use-trailing-return-type` and
    `readability-function-cognitive-complexity` — gtest test files, where the
    `TEST` / `EXPECT` / `ASSERT` macros expand to code we cannot edit.
  Do not blanket-suppress a file or a check: if a check is genuinely
  inapplicable more broadly, update the `.clang-tidy` denylist rationale
  instead.

## Commands

### Build (presets — recommended)
```bash
cmake --preset windows-debug          # configure (also linux-debug / macos-debug)
cmake --build --preset build-windows-debug
cmake --build --preset build-windows-debug-clean   # clean rebuild
```

Release builds:
```bash
cmake --preset windows-release
cmake --build --preset build-windows-release       # also build-windows-release-clean
```

### Test
```bash
ctest --preset test-windows-debug     # also linux-debug / macos-debug variants
```

### Sanitizers (ASan / UBSan)
```bash
cmake --preset windows-debugasan      # also linux-debugasan / macos-debugasan
cmake --build --preset build-windows-debugasan
ctest --preset test-windows-debugasan
```
On Linux/macOS this enables `-fsanitize=address,undefined`; on MSVC it enables
`/fsanitize:address`.

### Format
```bash
clang-format -i <file>                # picks up .clang-format at root
```

### Tidy (static analysis)
```bash
cmake --preset windows-tidy           # configure (also linux-tidy / macos-tidy)
cmake --build --preset build-windows-tidy
# Any finding fails the build (-warnings-as-errors=*); tidy builds must end clean.
```

### Disable tests
Pass `-DBUILD_TESTS=OFF` at configure time.

The functional CMake toggles are `ENABLE_SANITIZERS` (set by the `*-debugasan`
presets) and `ENABLE_CLANG_TIDY` (set by the `*-tidy` presets); both default OFF.
`ENABLE_COVERAGE` is declared but not yet wired to any preset.

## Conventions
- **Extensions:** `.h` for headers, `.cc` for sources — never `.hpp` / `.cpp`
- **Header guards:** `#pragma once` exclusively
- **Brace style:** Allman (braces on new line for functions, classes, namespaces, control flow)
- **Indentation:** 2 spaces, no tabs, 80-column limit
- **Return types:** trailing return type (`auto f() -> T`) throughout
- **Attributes:** `[[nodiscard]]` on query / parse functions
- **Preset data:** `inline constexpr` registries with designated initializers
- **Namespace:** enums, presets, `ItemFactory`, and serialization helpers are
  grouped under `namespace item` (the item/builder classes themselves are in the
  global namespace)
- **Tests:** colocated with source (`src/core/item_generator/test/`), suffixed `_test.cc`
- **File-locals:** anonymous namespaces (no `static` for internal linkage)
- **Includes:** `SortIncludes: true` — clang-format orders them; library headers grouped separately
- **UUIDs:** non-copyable, movable (each instance is unique by construction)
- **NOLINT:** requires a justification — see Static analysis (clang-tidy)

## Watch out for
- **Windows builds need an MSVC environment** — `base-windows` uses the Ninja
  Multi-Config generator, which cannot locate `cl.exe`, `rc.exe` or the Windows
  SDK on its own. Run `cmake` from a "x64 Native Tools Command Prompt for VS"
  (or Developer PowerShell with `-Arch x64`) so those tools are on `PATH`. No paths are
  hardcoded in the presets.
- **`CMakeUserPresets.json`** holds optional machine-local presets (gitignored,
  never committed). Add new presets there that `inherits` a shared preset — you
  cannot reuse a shared preset name.
- **`.clangd`** expects `compile_commands.json` at `build/windows-debug`. If you
  build on Linux/macOS, update this path or symlink.
- **Conan runs automatically** during `cmake` configure (CMakeLists.txt calls
  `conan install` if the toolchain isn't found). No separate step needed.
- **`build/` is gitignored** — never edit files inside it.
- **clang-tidy must be on PATH** for the `*-tidy` presets (VS Installer component
  "C++ Clang tools for Windows" or `winget install LLVM.LLVM`); configure fails
  with guidance otherwise.
- **`cmake_presets_info.txt` and `notes.txt`** are scratch files, not build
  artifacts. `NUL` is a stray artifact (a captured Visual Studio Developer
  Command Prompt banner) and should be deleted.
