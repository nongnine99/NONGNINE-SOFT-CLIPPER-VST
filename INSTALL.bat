@echo off
setlocal
cd /d "%~dp0"
set "PLUGIN=%CD%\build\NONGNINE_CLIPPER_artefacts\Release\VST3\NONGNINE CLIPPER.vst3"
if not exist "%PLUGIN%\" (
  echo [ERROR] Plugin bundle not found:
  echo "%PLUGIN%"
  echo Run BUILD.bat first and wait until it completes.
  pause
  exit /b 1
)
set "DEST=%COMMONPROGRAMFILES%\VST3\NONGNINE CLIPPER.vst3"
echo Installing NONGNINE CLIPPER...
if not exist "%COMMONPROGRAMFILES%\VST3" mkdir "%COMMONPROGRAMFILES%\VST3"
if exist "%DEST%" rmdir /s /q "%DEST%"
robocopy "%PLUGIN%" "%DEST%" /E /NFL /NDL /NJH /NJS >nul
if errorlevel 8 (
  echo [ERROR] Install failed. Right-click INSTALL.bat and choose Run as administrator.
  pause
  exit /b 1
)
echo.
echo [SUCCESS] Installed to:
echo "%DEST%"
echo.
echo In FL Studio: Options ^> Manage plugins ^> Find installed plugins.
pause
