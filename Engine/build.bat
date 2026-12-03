@echo off
cd /d "%~dp0"
g++ -g -Wall -o game.exe core\*.cpp -Iraylib\include -Lraylib\lib -lraylib -lopengl32 -lgdi32 -lwinmm
if errorlevel 1 (
    echo Build failed.
    exit /b 1
)
echo Built game.exe
