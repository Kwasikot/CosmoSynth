@echo off
cd /d "%~dp0build\release"
if not exist FormantSynth.exe (
    echo FormantSynth.exe not found. Run build.bat first.
    exit /b 1
)
if not exist Qt5OpenGL.dll (
    copy /Y "D:\Qt\5.12.12\mingw73_64\bin\Qt5OpenGL.dll" . >nul 2>&1
)
if not exist qwt.dll (
    copy /Y "%~dp03PartyLibs\lib\qwt.dll" . >nul 2>&1
)
if not exist midi_data (
    xcopy /E /I /Y "%~dp0midi_data" midi_data\ >nul
)
if not exist patches (
    xcopy /E /I /Y "%~dp0patches" patches\ >nul
)
if not exist settings (
    xcopy /E /I /Y "%~dp0settings" settings\ >nul
)
set PATH=%CD%;D:\Qt\5.12.12\mingw73_64\bin;C:\msys64\mingw64\bin;%PATH%
if "%~1"=="" (
    start "" FormantSynth.exe
) else (
    start "" FormantSynth.exe %*
)
