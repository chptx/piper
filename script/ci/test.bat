:: test
echo "TEST START"
del %WORKSPACE%\build\test-reports\*.xml
cd %WORKSPACE%\build
if not defined CI_BUILD_TYPE set CI_BUILD_TYPE="Release"
ctest -C %CI_BUILD_TYPE% -V -E piper
echo "TEST END"
::ctest -V -E piper
