@echo off
rem Build script. Run from Developer PowerShell / Developer Command Prompt: .\build.bat
setlocal
cd /d "%~dp0"

if not exist build mkdir build

rem miniaudio is large: compile it only once
if not exist build\miniaudio.obj (
    cl /nologo /c /O2 /Fobuild\miniaudio.obj external\miniaudio\miniaudio.c || exit /b 1
)

rem Build our own code (all .cpp in src\cpp) into build\debug.exe
cl /nologo /EHsc /W4 /std:c++17 /utf-8 /I src\header /I external\miniaudio /Fobuild\ /Febuild\debug.exe cmd\debug.cpp src\cpp\*.cpp build\miniaudio.obj
