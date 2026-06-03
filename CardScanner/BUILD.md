# Building CardScanner

## CMake

The project is built with CMake (3.16+). It uses **vcpkg** as the CMake toolchain; the toolchain file is set in **CMake User Presets** (`CMakeUserPresets.json`), so configuring with a preset (e.g. **Qt-Debug** or **Qt-Release**) automatically uses vcpkg. Dependencies can be added in `vcpkg.json`.

**Configure** (from the project root, e.g. `CardScanner`):

```bash
cmake -B out/build -G "Visual Studio 17 2022" -A x64
```

If Qt is not found, set `CMAKE_PREFIX_PATH` to your Qt installation, for example:

```bash
cmake -B out/build -G "Visual Studio 17 2022" -A x64 -DCMAKE_PREFIX_PATH="C:/Qt/6.10.2/msvc2022_64"
```

**Build:**

```bash
cmake --build out/build --config Debug
```

The executable is produced in `out/build/Debug/CardScanner.exe` (or `Release` for a Release build). With the **Ninja** preset it may be in `out/build/debug/CardScanner.exe`; with **Visual Studio** it is often in `out/build/x64-Debug/Debug/CardScanner.exe` (the exact path depends on your preset and generator).

**Qt DLLs (deployment)**  
Deployment runs automatically as part of every build (the **deploy_qt** target runs after **CardScanner**). Qt DLLs are copied into the same folder as `CardScanner.exe`. Run the app from that folder, or in Visual Studio set **CardScanner**’s debug working directory to that folder (e.g. `$(OutDir)`). If you get “dependent DLL was not found”, confirm the exe and Qt DLLs are in the same directory.

You can open the `CardScanner` folder in **Visual Studio** (File → Open → Folder) or **Qt Creator** and use the built-in CMake support.

---

## C++ Build Insights / MSVC toolset warning

If the build reports **MSVC toolset version has not been determined** or **C++ Build Insights: failure occurred during data collection** (vcperf.exe / NT Kernel Logger), the build can still succeed; these are optional profiling features. To stop the warnings:

1. **Turn off Build Insights trace collection**  
   **Tools** → **Options** → **Build Insights** → **Trace Collection**  
   Uncheck any option that enables collection (e.g. **Template Instantiation Collection** or “Enable trace collection”). Apply and rebuild.

2. **Optional:** If you need Build Insights, run Visual Studio as administrator, or from an elevated Command Prompt stop any existing trace:  
   `logman query -ets` then `xperf -stop` if **NT Kernel Logger** is running.

---

## Insta360 Link – gimbal and zoom

Pan/tilt and zoom controls talk to the **Insta360 Link Controller** desktop app over WebSocket. To use them: (1) Install and run the Insta360 Link Controller on this PC. (2) Connect your Insta360 Link camera via USB. (3) Start CardScanner; it connects to ws://127.0.0.1:8765 by default. If connection fails, the Controller may use a different port; change Insta360LinkSession::defaultPort in code if needed.
