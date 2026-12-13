@echo off
rem Builds DeskHamlet.exe (Visual Studio 2022 C++ tools; Python + Pillow for the art)
setlocal
cd /d "%~dp0"
if not exist build\atlas.bin python assets\build.py || exit /b 1
for /f "usebackq delims=" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -property installationPath`) do set "VS=%%i"
call "%VS%\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1
cd src
set "OUT=..\DeskHamlet.exe" & set "X="
if "%1"=="test" (set "OUT=..\build\t\T.exe" & set "X=/DKOYTEST" & if not exist ..\build\t mkdir ..\build\t)
rc /nologo /fo ..\build\koy.res koy.rc || exit /b 1
cl /nologo /std:c++17 /utf-8 /O2 /GL /GS- /GR- /EHs-c- /D_HAS_EXCEPTIONS=0 /MT /W3 %X% /DUNICODE /D_UNICODE koy.cpp ..\build\koy.res /Fo..\build\ /Fe%OUT% /link /LTCG /SUBSYSTEM:WINDOWS /MANIFEST:NO user32.lib gdi32.lib shell32.lib advapi32.lib cabinet.lib dwmapi.lib winmm.lib winhttp.lib bcrypt.lib ole32.lib uuid.lib || exit /b 1
