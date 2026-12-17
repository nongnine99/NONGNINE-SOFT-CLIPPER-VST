@echo off
setlocal
cd /d "%~dp0"
where cmake >nul 2>nul
if errorlevel 1 (
  echo [ERROR] CMake not found. Install CMake and add it to PATH.
  pause
  exit /b 1
)
where git >nul 2>nul
if errorlevel 1 (
  echo [ERROR] Git not found. Install Git and add it to PATH.
  pause
  exit /b 1
)
echo Building NONGNINE CLIPPER. First build downloads JUCE and needs internet.
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
if errorlevel 1 goto fail
cmake --build build --config Release
if errorlevel 1 goto fail
echo.
echo BUILD COMPLETE. Run INSTALL.bat to copy the VST3 into your system VST3 folder.
pause
exit /b 0
:fail
echo.
echo BUILD FAILED. Check that Visual Studio 2022 C++ workload is installed.
pause
exit /b 1
