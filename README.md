# SCT5_0

Qt6 Widgets kiosk application for Raspberry Pi (Raspberry Pi OS Lite 64-bit, Pi 3B and later),
drawing full-screen with eglfs (no X or Wayland).

## Layout

```
src/
  main.cpp            start-up, main desktop and its buttons
  Core/               non-UI code (namespace Core)
  Forms/              dialog/screen framework: desktop, baseDialog, baseScreen (namespace Forms)
  runningLaneStats/   lane statistics panel (namespace runningLaneStats)
  settingsDialog/     settings dialog (namespace settingsDialog)
  timingScreen/       full-screen timing display (namespace timingScreen)
```

Includes are written relative to `src/`, e.g. `#include "Forms/baseDialog.h"`.

## Building

- Local (Ubuntu): `cmake -B build-local -S . && cmake --build build-local`
- Raspberry Pi (cross-compile): configure with `-DCMAKE_TOOLCHAIN_FILE=arm64-toolchain.cmake`
  (VS Code does this via `.vscode/settings.json`), then deploy with the "Deploy to Pi" task.
