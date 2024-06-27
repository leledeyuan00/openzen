@REM @REM this script is used to prepare the release zip
@REM @REM call this script from the root folder of the repository

@REM 1. build the OpenZen.dll, and C++ examples

if exist build (
    rd /S /Q build
)
mkdir build
cd build

cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . --config Release

cd ..

@REM 3. back to the root folder and build python libraries
powershell -Command ".\scripts\windows\release.ps1 py310"
powershell -Command ".\scripts\windows\release.ps1 py311"
