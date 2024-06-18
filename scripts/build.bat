@REM this script is used to prepare the release zip
@REM 1. build the OpenZen.dll, and C++ examples

cd ..


@REM mkdir build && cd build
if exist build (
    rd /S /Q build
)
mkdir build
dir
cd build

cmake ..
cmake --build .

@REM 2. build the python library
cd ../scripts/python/
powershell -Command ".\release.ps1 py310"
powershell -Command ".\release.ps1 py311"

cd ..