@echo off
setlocal

set ROOT=%~dp0
set ROOT=%ROOT:~0,-1%
set BUILD=%ROOT%\build
set RELEASE=%BUILD%\release
set QT_BIN=D:\Qt\5.12.12\mingw73_64\bin

if not exist "%QT_BIN%\qmake.exe" (
    echo Qt not found at %QT_BIN%
    exit /b 1
)

set PATH=C:\msys64\mingw64\bin;%QT_BIN%;%PATH%

if not exist "%BUILD%" mkdir "%BUILD%"
cd /d "%BUILD%"
qmake "%ROOT%\FormantSynth.pro" CONFIG+=release || exit /b 1
mingw32-make -j4 || exit /b 1

copy /Y "%ROOT%\3PartyLibs\lib\qwt.dll" "%RELEASE%\" >nul
copy /Y "%QT_BIN%\Qt5OpenGL.dll" "%RELEASE%\" >nul
"%QT_BIN%\windeployqt.exe" "%RELEASE%\FormantSynth.exe"

for %%D in (settings midi_data patches images) do (
    if exist "%ROOT%\%%D" (
        xcopy /E /I /Y "%ROOT%\%%D" "%RELEASE%\%%D\" >nul
    )
)

echo.
echo Build complete: %RELEASE%\FormantSynth.exe
echo Run: %ROOT%\run.bat
