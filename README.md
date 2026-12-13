# Penguin Blaster 🐧💣

A cross-platform 2D Bomberman-style game for 1–4 players, written in C++ using **SFML 2.6**.

Thanks to **CMake FetchContent**, SFML is automatically downloaded and configured during the initial project configuration — no manual installation of SFML or package managers (like vcpkg or Conan) is required.

---

## 🛠️ Prerequisites & Compiler Installation

Before building, you need **CMake (>= 3.21)** and a working C++ compiler installed on your system.

### 1. CMake Installation
* **Windows:** Download the installer from the [official CMake Download page](https://cmake.org/download/) or run:
  ```cmd
  winget install Kitware.CMake
  ```
* **Linux (Ubuntu/Debian):**
  ```bash
  sudo apt install cmake
  ```
* **macOS:**
  ```bash
  brew install cmake
  ```

---

### 2. C++ Compiler Installation

#### 🪟 Windows (Choose one of the following options)

* **Option A: Visual Studio (MSVC) — Recommended & Easiest**
  1. Download [Visual Studio Community](https://visualstudio.microsoft.com/vs/community/).
  2. In the Visual Studio Installer, select the **Desktop development with C++** workload.
  3. Under *Installation details* on the right, ensure that **C++ CMake tools for Windows** is checked.
  4. Visual Studio provides the MSVC compiler (`cl`), CMake, and the ninja build system out of the box.

* **Option B: MinGW-w64 (GCC / G++)**
  1. Follow the official Visual Studio Code guide: [Installing the MinGW-w64 toolchain](https://code.visualstudio.com/docs/cpp/config-mingw#_installing-the-mingw-w64-toolchain) to install MSYS2 and the MinGW-w64 GCC toolchain (`ucrt64`).
  2. Ensure the `bin` directory (typically `C:\msys64\ucrt64\bin`) is added to your Windows `PATH` environment variable.
  3. Verify installation in a terminal:
     ```cmd
     g++ --version
     ```

* **Option C: Clang / LLVM (Clang++)**
  1. Download the Windows installer (e.g. `LLVM-...-win64.exe`) from [LLVM Releases](https://releases.llvm.org/) or [LLVM GitHub Releases](https://github.com/llvm/llvm-project/releases).
  2. During setup, select the option to **Add LLVM to the system PATH**.
  3. Verify installation in a terminal:
     ```cmd
     clang++ --version
     ```
  4. *(Recommended)* Install Ninja for fast builds: `winget install Ninja-build.Ninja`.

---

#### 🐧 Linux (Ubuntu / Debian / WSL)
Building SFML from source on Linux requires a C++ compiler (`g++` or `clang++`) along with system development libraries for windowing, graphics, and audio:
```bash
sudo apt update
sudo apt install -y build-essential cmake git \
  libx11-dev libxrandr-dev libxcursor-dev libxi-dev libudev-dev \
  libgl1-mesa-dev libglu1-mesa-dev libopenal-dev
```
*(On Fedora: `sudo dnf install gcc-c++ cmake git libX11-devel libXrandr-devel libXcursor-devel libXi-devel systemd-devel mesa-libGL-devel openal-soft-devel`)*.

---

#### 🍎 macOS
1. Install Xcode Command Line Tools (includes `clang` and `clang++`):
   ```bash
   xcode-select --install
   ```
2. Install CMake (e.g., via Homebrew):
   ```bash
   brew install cmake
   ```

---

## 🚀 Opening and Running in an IDE (Recommended for Students)

### Visual Studio (Windows)
1. Open Visual Studio and select **Open a local folder**.
2. Select the root `penguin-blaster` project folder.
3. Visual Studio will automatically detect `CMakeLists.txt` and presets.
4. From the configuration dropdown, select e.g. `Visual Studio Debug` or `Visual Studio Release`.
5. Select `penguin-blaster.exe` as the startup item and press **F5** (or click the green Start button).

### Visual Studio Code (Cross-platform)
1. Open the project folder in VS Code.
2. Install the **CMake Tools** extension (`ms-vscode.cmake-tools`).
3. When prompted, select a Configure Preset (e.g. `windows-msvc`, `windows-mingw-debug`, `windows-clang-debug`, `linux-debug`, or `macos-debug`).
4. Click **Build** or **Play** on the bottom status bar.

### CLion (Cross-platform)
1. Select *File -> Open...* and choose the `penguin-blaster` directory.
2. CLion will load the CMake project automatically.
3. Select your desired profile (Debug or Release) and click the green **Run** button.

---

## 💻 Building and Running via Command Line

### Option 1: Using provided scripts

#### 🪟 Windows (cmd / PowerShell):
Build:
```cmd
scripts\windows\build.bat [debug|release]
```
Run:
```cmd
scripts\windows\run.bat [debug|release]
```

#### 🐧 Linux:
Make the scripts executable once:
```bash
chmod +x scripts/linux/*.sh
```
Build:
```bash
./scripts/linux/build.sh [debug|release]
```
Run:
```bash
./scripts/linux/run.sh [debug|release]
```

#### 🍎 macOS:
Make the scripts executable once:
```bash
chmod +x scripts/macos/*.sh
```
Build:
```bash
./scripts/macos/build.sh [debug|release]
```
Run:
```bash
./scripts/macos/run.sh [debug|release]
```

---

### Option 2: Using CMake Presets

You can build using any preset configured in `CMakePresets.json`:

* **MinGW GCC (Windows):**
  ```bash
  cmake --preset windows-mingw-release
  cmake --build --preset windows-mingw-release
  ```
* **Clang (Windows):**
  ```bash
  cmake --preset windows-clang-release
  cmake --build --preset windows-clang-release
  ```
* **Linux (GCC / Clang):**
  ```bash
  cmake --preset linux-release
  cmake --build --preset linux-release
  ```
* **macOS (AppleClang):**
  ```bash
  cmake --preset macos-release
  cmake --build --preset macos-release
  ```

---

### Option 3: Universal CMake commands (Works everywhere)

Standard CMake commands without presets or scripts:

1. **Configure:**
   ```bash
   cmake -B build -DCMAKE_BUILD_TYPE=Release
   ```
2. **Build:**
   ```bash
   cmake --build build --config Release
   ```
3. **Run:**
   * **Windows:**
     ```cmd
     build\Release\penguin-blaster.exe
     ```
     *(or `build\penguin-blaster.exe` with single-config generators like MinGW/Ninja)*
   * **Linux / macOS:**
     ```bash
     ./build/penguin-blaster
     ```

---

## 🎮 Game Controls

* **Player 0:** `W`, `S`, `A`, `D` + `Space` (Place Bomb)
* **Player 1:** `Arrow Keys` + `Enter` (Place Bomb)
* **Player 2:** `I`, `J`, `K`, `L` + `P` (Place Bomb)
* **Player 3:** `8`, `5`, `4`, `6` (Numpad) + `0` (Place Bomb)
* **Escape:** Back to menu / Exit submenu
