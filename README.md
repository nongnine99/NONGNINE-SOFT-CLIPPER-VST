# NONGNINE CLIPPER v1.1

A JUCE-based Windows VST3 / Standalone soft clipper prototype.

## Controls
- **DRIVE**: input gain before the soft clip curve.
- **THRESHOLD**: clipping ceiling / soft-knee position.
- **POST**: output gain.
- **MIX**: dry/wet blend.

## UI
Dark studio-style interface, acid-lime and orange palette, a silly animated mascot that wobbles harder as DRIVE increases, plus a simple output activity bar.

## Build and install (Windows)
1. Install **Visual Studio 2022** and select **Desktop development with C++**.
2. Install **CMake** and **Git**, and ensure both are available in PATH.
3. Double-click `BUILD.bat`. The first build downloads JUCE 8.0.6, so internet is required.
4. When the build succeeds, double-click `INSTALL.bat`. Approve administrator access if Windows asks.
5. In FL Studio, open **Options > Manage plugins > Find installed plugins** and search for `NONGNINE CLIPPER`.

The build output is expected under `build/NONGNINE_CLIPPER_artefacts/Release/VST3/`.

## Important
This is source code plus build/install scripts, not a precompiled VST3 installer. The clipper is an original smooth exponential soft-knee design inspired by the workflow of Fruity Soft Clipper; it is not a bit-for-bit recreation. Always level-match and test at moderate monitoring volume.
