:: test
del %WORKSPACE%\build\test-reports\*.xml
cd %WORKSPACE%\build
:: ctest -C %CI_BUILD_TYPE% -V -E piper
ctest -V -E piper
