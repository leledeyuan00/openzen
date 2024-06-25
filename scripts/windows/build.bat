@REM this script is used to prepare the release zip
@REM call this script from the root folder of the repository

@REM 1. build the OpenZen.dll, and C++ examples

if exist build (
    rd /S /Q build
)
mkdir build
cd build

cmake ..
cmake --build .

@REM 2. copy the setup.py file to the build directory
$sourceFile = "../scripts/python/setup.py"
$destinationDir = "."
Copy-Item -Path $sourceFile -Destination $destinationDir

@REM 3. back to the root folder and build python libraries
cd ..
powershell -Command ".\scripts\windows\release.ps1 py310"
powershell -Command ".\scripts\windows\release.ps1 py311"
