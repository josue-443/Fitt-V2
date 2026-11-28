
@echo off
setlocal
cd /d "%~dp0"

set "VS=C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools"

if not exist "%VS%\VC\Auxiliary\Build\vcvars64.bat" (
    echo [ERROR] Visual Studio Build Tools not found.
    pause
    exit /b 1
)

call "%VS%\VC\Auxiliary\Build\vcvars64.bat"

if errorlevel 1 goto fail

set "ROOT=%~dp0.."
set "SDK=%ROOT%\dependencies\KeyAuth-SDK"

echo [1/2] Compiling FITT_AUTH...

cl /nologo /EHsc /std:c++17 /O2 /MD /D_CRT_SECURE_NO_WARNINGS /DWIN32_LEAN_AND_MEAN main.cpp /I"%SDK%" /I"%SDK%\curl" /I"%SDK%\libsodium" /I"%SDK%\nlohmann" /link /SUBSYSTEM:WINDOWS "%SDK%\x64\Release\library_x64.lib" "%SDK%\curl\libcurl.lib" "%SDK%\libsodium\libsodium.lib" user32.lib gdi32.lib comctl32.lib shell32.lib ole32.lib /OUT:FITT_Auth.exe


if errorlevel 1 goto fail

echo.
echo BUILD_OK - FITT_Auth.exe
pause
exit /b 0

:fail
echo.
echo BUILD_FAILED
pause
exit /b 1
