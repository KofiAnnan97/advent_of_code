# Windows CMake Setup

## Requirements
- CMAKE 4.1 or greater
- VS Code Build Tools (C++ redistributables) 2019 or newer

## Build 
```pwsh
# Configure CMAKE compiler
cmake -S . -B build -G "MinGW Makefiles" `
-DCMAKE_C_COMPILER="C:/path/to/bin/gcc.exe" `
-DCMAKE_CXX_COMPILER="C:/path/to/bin/g++.exe"
# Build project under /build directory
cmake --build build
```

## Run
```pwsh
.\build\day_<num>.exe 
```