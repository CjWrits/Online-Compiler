@echo off
echo Compiling C++ compiler...
g++ -std=c++17 compiler.cpp -o compiler.exe
if %errorlevel% equ 0 (
    echo Compilation successful!
    echo Running compiler...
    compiler.exe
) else (
    echo Compilation failed! Make sure you have g++ installed.
    pause
)
