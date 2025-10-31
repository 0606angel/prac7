@echo off

REM Create directories if they don't exist
if not exist "bin" mkdir "bin"
if not exist "output" mkdir "output"

echo Compiling...
REM Compile standard library modules first
g++ -std=c++20 -fmodules-ts -c -x c++-system-header iostream

REM Compile modules next
g++ -std=c++20 -fmodules-ts -c LibUtility.cpp -o bin/LibUtility.o
g++ -std=c++20 -fmodules-ts -c UJImage.cpp -o bin/UJImage.o

REM Compile main
g++ -std=c++20 -fmodules-ts -c main.cpp -o bin/main.o

REM Link everything
g++ -std=c++20 bin/LibUtility.o bin/UJImage.o bin/main.o -o bin/app.exe

echo Cleaning up...
del bin\*.o
rmdir /s /q gcm.cache 2>nul

echo Running...
if exist "bin\app.exe" (
    bin\app.exe
) else (
    echo Compilation failed - executable not created
)

pause