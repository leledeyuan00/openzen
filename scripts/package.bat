@REM 3. zip and release

cd ..
@REM Get current time 
set dt=%DATE:~6,4%%DATE:~0,2%%DATE:~3,2%-%TIME:~0,2%%TIME:~3,2%
set dt=%dt: =0%

@REM Get git commit hash and save it to a file
FOR /F "tokens=*" %%g IN ('git rev-parse --short HEAD') do (SET GIT_COMMIT_HASH=%%g)

@REM Set artifact filename
set ARTIFACT_FILENAME=OpenZen-win-x64-%dt%-%GIT_COMMIT_HASH%
mkdir %ARTIFACT_FILENAME% && cd %ARTIFACT_FILENAME%

@REM Copy the files to the artifact folder

mkdir cpp
xcopy /E /I /Y ..\build\examples\Debug\*.exe cpp

mkdir python
copy ..\scripts\python\*.pyd python
copy ..\examples\ExamplePython.py python

mkdir dll
copy ..\build\Debug\OpenZen.dll dll
copy ..\build\SiUSBXp.dll dll

mkdir lib
copy ..\build\Debug\OpenZen.lib lib

mkdir include
xcopy /E /I /Y ..\include include

echo To run cpp and python examples, please copy the contents of the dll folder those folders. > README.txt

cd ..
tar acvf %ARTIFACT_FILENAME%.zip %ARTIFACT_FILENAME%

cd scripts