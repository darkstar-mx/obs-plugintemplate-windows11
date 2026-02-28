# OBS Bracket Plugin

This repository is based on the official `obsproject/obs-plugintemplate` and is the starting point for an OBS Studio plugin focused on bracket/tournament overlays.

## Status

Current state:

* Template cloned and renamed to `obs-bracket-plugin`
* Build metadata updated (`buildspec.json`)
* Minimal plugin module entrypoint customized

## Next Steps

* Define plugin scope (source, filter, dock, frontend tool, or websocket integration)
* Design bracket data model (players, rounds, matches, scores)
* Implement rendering or scene integration strategy
* Add settings UI and data import/export

## Template Documentation

The plugin template is meant to be used as a starting point for OBS Studio plugin development. It includes:

* Boilerplate plugin source code
* A CMake project file
* GitHub Actions workflows and repository actions

## Supported Build Environments

| Platform  | Tool   |
|-----------|--------|
| Windows   | Windows 11 SDK (10.0.22000+) + Visual Studio 18 |
| macOS     | XCode 16.0 |
| Windows (Visual Studio 18) | CMake 4.1.2-msvc8 (Visual Studio bundled) |
| macOS | CMake 3.30.5 |
| Ubuntu 24.04 | CMake 3.28.3 |
| Ubuntu 24.04 | `ninja-build` |
| Ubuntu 24.04 | `pkg-config` |
| Ubuntu 24.04 | `build-essential` |

## Quick Start (Template)

An absolute bare-bones [Quick Start Guide](https://github.com/obsproject/obs-plugintemplate/wiki/Quick-Start-Guide) is available in the wiki.

## Documentation (Template)

All documentation can be found in the [Plugin Template Wiki](https://github.com/obsproject/obs-plugintemplate/wiki).

Suggested reading to get up and running:

* [Getting started](https://github.com/obsproject/obs-plugintemplate/wiki/Getting-Started)
* [Build system requirements](https://github.com/obsproject/obs-plugintemplate/wiki/Build-System-Requirements)
* [Build system options](https://github.com/obsproject/obs-plugintemplate/wiki/CMake-Build-System-Options)

## Build on Windows (PowerShell)

Run from the repository root:

```powershell
$env:PATH='C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin;' + $env:PATH
cmake --preset windows-x64
cmake --build build_x64 --config RelWithDebInfo --target obs-bracket-plugin --parallel
```

One-line variant:

```powershell
$env:PATH='C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin;'+$env:PATH; cmake --preset windows-x64; cmake --build build_x64 --config RelWithDebInfo --target obs-bracket-plugin --parallel
```

### What Each Step Does

1. Set `PATH` to use the Visual Studio bundled CMake first.
   - Version used in this environment: `cmake version 4.1.2-msvc8`
2. `cmake --preset windows-x64` configures the project for Windows x64 using:
    - Visual Studio 18 generator
    - Installed Windows SDK (10.0.22000+ required)
    - Local `.deps` dependency cache
3. During configure, the build system:
    - Validates compiler/SDK requirements
    - Sets up prebuilt OBS dependencies from `buildspec.json`
    - Configures/builds required OBS components under `.deps/obs-studio-*`
    - Generates Visual Studio project files in `build_x64`
4. `cmake --build ... --target obs-bracket-plugin` compiles and links the plugin target in `RelWithDebInfo`.
5. The build copies the plugin binary/resources into the run directory configured by the template.

### Build Output

* `build_x64\RelWithDebInfo\obs-bracket-plugin.dll`
* `build_x64\RelWithDebInfo\plugin-support.lib`

### Optional Cleanup/Reconfigure

If you need a clean reconfigure:

```powershell
Remove-Item -Recurse -Force build_x64 -ErrorAction SilentlyContinue
cmake --preset windows-x64
```

### `.deps` Changes Required In This Environment

The local build required additional dependency population inside nested OBS dependency folders:

1. Nested cache priming for OBS source build:
   - Copied `.deps/obs-deps-2025-07-11-x64` into `.deps/obs-studio-31.1.1/.deps/obs-deps-2025-07-11-x64`
   - Copied `.deps/obs-deps-qt6-2025-07-11-x64` into `.deps/obs-studio-31.1.1/.deps/obs-deps-qt6-2025-07-11-x64`
   - Copied hash marker files:
     - `.deps/.dependency_prebuilt_x64.sha256` -> `.deps/obs-studio-31.1.1/.deps/.dependency_prebuilt_x64.sha256`
     - `.deps/.dependency_qt6_x64.sha256` -> `.deps/obs-studio-31.1.1/.deps/.dependency_qt6_x64.sha256`

2. Nested x86 dependency fixes (needed by OBS Windows child configure):
   - Added Detours files to `.deps/obs-studio-31.1.1/.deps/obs-deps-2025-07-11-x86`:
     - `include/detours.h`
     - `lib/detours.lib`
   - Added Vulkan files to `.deps/obs-studio-31.1.1/.deps/obs-deps-2025-07-11-x86`:
     - `include/vulkan/*`
     - `lib/vulkan-1.lib`

These adjustments were required because nested OBS configure/build attempted to resolve x86-side dependencies from `.deps/obs-studio-31.1.1/.deps`, and the expected files were incomplete in this environment.

## GitHub Actions & CI

Default GitHub Actions workflows are available for the following repository actions:

* `push`: Run for commits or tags pushed to `master` or `main` branches.
* `pr-pull`: Run when a Pull Request has been pushed or synchronized.
* `dispatch`: Run when triggered by the workflow dispatch in GitHub's user interface.
* `build-project`: Builds the actual project and is triggered by other workflows.
* `check-format`: Checks CMake and plugin source code formatting and is triggered by other workflows.

The workflows make use of GitHub repository actions (contained in `.github/actions`) and build scripts (contained in `.github/scripts`) which are not needed for local development, but might need to be adjusted if additional/different steps are required to build the plugin.

### Retrieving build artifacts

Successful builds on GitHub Actions will produce build artifacts that can be downloaded for testing. These artifacts are commonly simple archives and will not contain package installers or installation programs.

### Building a Release

To create a release, an appropriately named tag needs to be pushed to the `main`/`master` branch using semantic versioning (e.g., `12.3.4`, `23.4.5-beta2`). A draft release will be created on the associated repository with generated installer packages or installation programs attached as release artifacts.

## Signing and Notarizing on macOS

Basic concepts of codesigning and notarization on macOS are explained in the correspodning [Wiki article](https://github.com/obsproject/obs-plugintemplate/wiki/Codesigning-On-macOS) which has a specific section for the [GitHub Actions setup](https://github.com/obsproject/obs-plugintemplate/wiki/Codesigning-On-macOS#setting-up-code-signing-for-github-actions).
