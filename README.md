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

## 📦 Runtime Assets & Windows OpenAL DLL

For the game to run correctly, two things must be present in the directory alongside the executable:
1. **Game Assets (`data/` folder):** Contains textures, sounds, and fonts.
2. **Audio DLL on Windows (`openal32.dll`):** SFML's Audio module relies on OpenAL.

> 💡 **Automatic Handling:** `CMakeLists.txt` is configured to **automatically copy** both the `data/` folder and `openal32.dll` (from SFML's bundled `extlibs`) to the output executable directory upon every build!

* **Why is `openal32.dll` needed only on Windows?**
  * On **Windows**, SFML uses the OpenAL dynamic link library (`openal32.dll`) which must be in the application folder or on the system PATH.
  * On **Linux**, OpenAL is installed as a system library (`libopenal.so` via `libopenal-dev`), which the dynamic linker resolves automatically.
  * On **macOS**, SFML uses Apple's native system framework (`OpenAL.framework`).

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
3. When prompted, select a Configure Preset:
   * Windows: `Visual Studio (Windows)`, `MinGW GCC Debug/Release`, or `Clang Debug/Release`
   * Linux: `Linux Debug` or `Linux Release`
   * macOS: `macOS Debug` or `macOS Release`
4. Click **Build** or **Play** on the bottom status bar.

### CLion (Cross-platform)
1. Select *File -> Open...* and choose the `penguin-blaster` directory.
2. CLion will load the CMake project automatically.
3. Select your desired profile (Debug or Release) and click the green **Run** button.

---

## 💻 Building and Running via Command Line

### Option 1: Using provided helper scripts

#### 🪟 Windows (cmd / PowerShell):
> **Note:** The Windows scripts use the **Visual Studio (MSVC)** toolchain by default (`windows-msvc` preset).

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

### Option 2: Using CMake Presets (Recommended CLI approach)

You can build using any preset configured in `CMakePresets.json`:

* **Visual Studio (MSVC - Windows):**
  ```bash
  cmake --preset windows-msvc
  cmake --build --preset windows-msvc-release
  ```
  Executable location: `build/windows-msvc/Release/penguin-blaster.exe` (or `build/windows-msvc/Debug/penguin-blaster.exe`)

* **MinGW GCC (Windows):**
  ```bash
  cmake --preset windows-mingw-release
  cmake --build --preset windows-mingw-release
  ```
  Executable location: `build/windows-mingw-release/penguin-blaster.exe`

* **Clang (Windows):**
  ```bash
  cmake --preset windows-clang-release
  cmake --build --preset windows-clang-release
  ```
  Executable location: `build/windows-clang-release/penguin-blaster.exe`

* **Linux (Unix Makefiles / GCC):**
  ```bash
  cmake --preset linux-release
  cmake --build --preset linux-release
  ```
  Executable location: `build/linux-release/penguin-blaster`

* **macOS (Clang):**
  ```bash
  cmake --preset macos-release
  cmake --build --preset macos-release
  ```
  Executable location: `build/macos-release/penguin-blaster`

---

### Option 3: Manual CMake commands (Without presets)

Standard CMake workflow:

1. **Configure:**
   ```bash
   cmake -B build -DCMAKE_BUILD_TYPE=Release
   ```
2. **Build:**
   ```bash
   cmake --build build --config Release
   ```
3. **Executable location:**
   * **Visual Studio generator (Multi-config):**
     ```cmd
     build\Release\penguin-blaster.exe
     ```
   * **MinGW / Unix Makefiles / Ninja (Single-config):**
     ```cmd
     build\penguin-blaster.exe      (Windows)
     ./build/penguin-blaster        (Linux / macOS)
     ```

---

## 🎮 Game Controls

* **Player 0:** `W`, `S`, `A`, `D` + `Space` (Place Bomb)
* **Player 1:** `Arrow Keys` + `Enter` (Place Bomb)
* **Player 2:** `I`, `J`, `K`, `L` + `P` (Place Bomb)
* **Player 3:** `8`, `5`, `4`, `6` (Numpad) + `0` (Place Bomb)
* **Escape:** Back to menu / Exit submenu
