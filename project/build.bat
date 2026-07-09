@echo off
cd /d d:\trae\project
mkdir build 2>nul
cd build
cmake .. -G "MinGW Makefiles"
if %errorlevel% equ 0 (
    mingw32-make
    if %errorlevel% equ 0 (
        echo Build succeeded!
        bin\graph_app.exe
    ) else (
        echo Build failed!
    )
) else (
    echo CMake failed!
)
