# SampleGame

A C++17 collision lab built with the GameEngine library and SFML 3. Its
four-panel visualizer exercises axis-aligned rectangle, circle, convex
polygon, and circle-versus-polygon collision tests. Overlapping shapes are
shown in green with a minimum-translation-vector arrow; separated shapes are
shown in red.

Select a test with **1-4**, move its second shape with **WASD** or the **arrow
keys**, and press **R** to reset all tests. The panels remain visible together
so the same movement can be compared across each algorithm.

Run the collision unit tests with:

```sh
ctest --test-dir build -C Debug --output-on-failure
```

The engine's `CollisionDetector` provides AABB overlap, circle/circle
intersection, and separating-axis tests for convex polygons and
circle/polygon pairs. Results include a normal pointing from shape A to shape
B and a penetration depth; moving B by the result's MTV separates overlapping
shapes. Edge-touching shapes are not considered overlapping.

## Requirements

Both platforms need:

- Git.
- CMake 3.28 or newer.
- A C++17 compiler.
- SFML 3's Graphics module and its window and system dependencies.
- Network access for the first configure and build, while SFML is installed.

Each platform setup section below installs these tools and libraries.

## Checkout

The repository contains the SampleGame project in `SampleGame/` and the
GameEngine project in the `GameEngine/` directory. GameEngine is a Git
submodule at `GameEngine/` that points to
`https://github.com/jmichlowitz/GameEngine.git`. The build uses this submodule
folder directly, so the engine must be checked out before you configure CMake.

To check out the game and get the engine as a submodule, clone with
`--recurse-submodules`:

```sh
git clone --recurse-submodules https://github.com/jmichlowitz/SampleGame.git
cd SampleGame
```

If you already cloned the game without the submodule, change to the repository
folder and run:

```sh
git submodule update --init --recursive
```

Run this command again after a pull if the engine submodule is missing or
empty. To confirm that the submodule is present, run `git submodule status`.
The output must show a commit hash before `GameEngine`.

## Windows setup

1. Install the tools:

   - Install Visual Studio 2022 or newer. Select the **Desktop development
     with C++** workload and a Windows SDK in the Visual Studio Installer.
   - Install [Git for Windows](https://git-scm.com/download/win).
   - Install CMake 3.28 or newer from
     [cmake.org](https://cmake.org/download/). During installation, select the
     option to add CMake to the system `PATH`.

2. Check out the game with its engine submodule as described in
   [Checkout](#checkout). Use PowerShell or Git Bash for the Git commands.

3. Install vcpkg. vcpkg is a package manager that installs SFML for the
   project. Open PowerShell and run these commands. Skip the clone and
   bootstrap commands if vcpkg is already installed:

   ```powershell
   $env:VCPKG_ROOT = "$env:USERPROFILE\vcpkg"
   [Environment]::SetEnvironmentVariable("VCPKG_ROOT", $env:VCPKG_ROOT, "User")
   git clone https://github.com/microsoft/vcpkg.git "$env:VCPKG_ROOT"
   & "$env:VCPKG_ROOT\bootstrap-vcpkg.bat"
   ```

   The second command saves `VCPKG_ROOT` for future terminals. If vcpkg is
   already installed in another folder, set `VCPKG_ROOT` to that folder
   instead.

4. Open a new **Developer PowerShell for Visual Studio**. Change to the
   repository folder, then configure, build, and run the game:

   ```powershell
   cd path\to\SampleGame
   cmake -S . -B build `
     -DCMAKE_TOOLCHAIN_FILE="$env:VCPKG_ROOT\scripts\buildsystems\vcpkg.cmake" `
     -DVCPKG_TARGET_TRIPLET=x64-windows
   cmake --build build --config Release
   .\build\Release\SampleGame.exe
   ```

   The first configure reads `vcpkg.json` and installs SFML 3 with vcpkg. This
   step needs network access and can take several minutes. If
   `$env:VCPKG_ROOT` is empty in the new terminal, run
   `$env:VCPKG_ROOT = "$env:USERPROFILE\vcpkg"` and configure again.

   For a single-configuration CMake generator, run
   `.\build\SampleGame.exe` instead.

## macOS setup

1. Install the tools. Open Terminal and run:

   ```sh
   xcode-select --install
   ```

   This installs the Xcode Command Line Tools, including the C++ compiler and
   Git. Install [Homebrew](https://brew.sh) if it is not installed yet. Then
   install CMake and SFML:

   ```sh
   brew install cmake sfml
   ```

   Check that CMake is version 3.28 or newer:

   ```sh
   cmake --version
   ```

2. Check out the game with its engine submodule as described in
   [Checkout](#checkout).

3. From the repository folder, configure, build, and run the game:

   ```sh
   cmake -S . -B build \
     -DCMAKE_PREFIX_PATH="$(brew --prefix sfml)"
   cmake --build build
   ./build/SampleGame
   ```

   `$(brew --prefix sfml)` gives the Homebrew SFML folder on both Apple Silicon
   and Intel Macs. The first configure needs network access only if the tools
   or SFML are not installed yet.

## Visual Studio Code

Install the **CMake Tools** (`ms-vscode.cmake-tools`) and **C/C++**
(`ms-vscode.cpptools`) extensions. Check out the game with its engine submodule
as described in [Checkout](#checkout), then open the repository folder.

On Windows, the workspace uses the vcpkg installation at
`%USERPROFILE%\vcpkg`. If vcpkg is installed elsewhere, update the
`CMAKE_TOOLCHAIN_FILE` argument in `.vscode/tasks.json`. Press **F5** to
configure, build, and launch the Debug executable with the C++ debugger.

On macOS, select the Apple Clang kit. Edit `.vscode/settings.json` to remove
`CMAKE_TOOLCHAIN_FILE` and `VCPKG_TARGET_TRIPLET`, then set
`CMAKE_PREFIX_PATH` to the output of `brew --prefix sfml`. For example, on
Apple Silicon:

```json
{
    "cmake.configureSettings": {
        "CMAKE_PREFIX_PATH": "/opt/homebrew/opt/sfml"
    }
}
```

Run `brew --prefix sfml` to get the exact folder on your Mac. Then run
**CMake: Configure** and **CMake: Build**. To launch the game, run
`./build/SampleGame` from the repository folder in Terminal. The included
F5 launch configuration uses the Windows debugger and is for Windows only.
