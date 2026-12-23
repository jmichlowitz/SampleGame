# TriangleGame

A minimal C++17 game using the GameEngine library and SFML 3. It opens a
960-by-540 window and draws a colored triangle. Hold the left arrow key to
rotate counter-clockwise or the right arrow key to rotate clockwise. Holding
both keys stops rotation. Rotation pauses when the window is unfocused.
Resizing keeps the triangle centered and scales it proportionally.

The repository contains the TriangleGame project in `TriangleGame/` and the
GameEngine project in the sibling `GameEngine/` directory. GameEngine is a Git
submodule at `GameEngine/` and points to
`https://github.com/jmichlowitz/GameEngine.git`. Clone the game with its
submodule so the engine is checked out automatically:

```sh
git clone --recurse-submodules https://github.com/jmichlowitz/TriangleGame.git
```

If you already cloned the game without the submodule, run:

```sh
git submodule update --init --recursive
```

## Requirements

- CMake 3.28 or newer.
- A C++17 compiler:
  - **Windows:** Visual Studio 2022 or newer with the **Desktop development
    with C++** workload and a Windows SDK.
  - **macOS:** Xcode Command Line Tools.
- Git.
- SFML 3's Graphics module. The Windows vcpkg manifest installs SFML and its
  window and system dependencies automatically.

## Windows setup

1. Install Visual Studio 2022 or newer with the **Desktop development with
   C++** workload. Install [Git for Windows](https://git-scm.com/download/win)
   and CMake 3.28 or newer if needed.
2. Install vcpkg. In PowerShell (skip the clone and bootstrap if vcpkg is
   already installed):

   ```powershell
   $env:VCPKG_ROOT = "$env:USERPROFILE\vcpkg"
   git clone https://github.com/microsoft/vcpkg.git "$env:VCPKG_ROOT"
   & "$env:VCPKG_ROOT\bootstrap-vcpkg.bat"
   ```

3. Open a **Developer PowerShell for Visual Studio**, change to the repository
   folder, and configure, build, and run:

   ```powershell
   cmake -S . -B build `
     -DCMAKE_TOOLCHAIN_FILE="$env:VCPKG_ROOT\scripts\buildsystems\vcpkg.cmake" `
     -DVCPKG_TARGET_TRIPLET=x64-windows
   cmake --build build --config Release
   .\build\Release\TriangleGame.exe
   ```

   For a single-configuration CMake generator, run `.\build\TriangleGame.exe` instead.

## macOS setup

1. Install the Xcode Command Line Tools and Homebrew if needed:

   ```sh
   xcode-select --install
   brew install cmake sfml
   ```

2. From the repository folder, configure, build, and run:

   ```sh
   cmake -S . -B build \
     -DCMAKE_PREFIX_PATH="$(brew --prefix sfml)"
   cmake --build build
   ./build/TriangleGame
   ```

## Visual Studio Code

Install the **CMake Tools** (`ms-vscode.cmake-tools`) and **C/C++**
(`ms-vscode.cpptools`) extensions. Open the repository folder, select an MSVC x64
kit on Windows or the Apple Clang kit on macOS. The workspace uses the vcpkg
installation at `%USERPROFILE%\vcpkg` on Windows. If vcpkg is installed
elsewhere, update `CMAKE_TOOLCHAIN_FILE` in `.vscode/settings.json`. On macOS,
set `CMAKE_PREFIX_PATH` to the Homebrew SFML prefix. Run **CMake: Configure**;
on Windows, press **F5** to build and launch `TriangleGame` with the configured
C++ debugger.
