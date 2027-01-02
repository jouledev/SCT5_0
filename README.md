# SCT5_0

Qt6 Widgets kiosk application for Raspberry Pi (Raspberry Pi OS Lite 64-bit, Pi 3B and later),
drawing full-screen with eglfs (no X or Wayland).

Decisions, plans and current state: [docs/PROJECT.md](docs/PROJECT.md).

## Layout

```
src/
  main.cpp            start-up: display backend, fonts, main desktop, opens the landing screen
  Core/               non-UI code (namespace Core)
  Forms/              dialog/screen framework: desktop, baseDialog, baseScreen, verticalLabel (namespace Forms)
    mainLanding/      landing screen and its buttons: Settings, Timing, Exit (namespace Forms::mainLanding)
    runningLaneStats/ lane statistics panel (namespace Forms::runningLaneStats)
    settingsDialog/   settings dialog (namespace Forms::settingsDialog)
    timingScreen/     full-screen timing display (namespace Forms::timingScreen)
docs/
  PROJECT.md          project document: decisions, plans and current state
resources/
  resources.qrc       list of files built into the app
  fonts/              Noto Sans, the app's default font (licence: OFL.txt)
```

Namespaces match the folders: code in `src/Forms/timingScreen/` is in `Forms::timingScreen`.

Includes are written relative to `src/`, e.g. `#include "Forms/baseDialog.h"`.

## Building

- Local (Ubuntu): `cmake -B build-local -S . && cmake --build build-local`
- Raspberry Pi (cross-compile): configure with `-DCMAKE_TOOLCHAIN_FILE=arm64-toolchain.cmake`
  (VS Code does this via `.vscode/settings.json`), then deploy with the "Deploy to Pi" task.
