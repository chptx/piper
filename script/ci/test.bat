@echo off
:: test
del %WORKSPACE%\build\test-reports\*.xml
:: ctest -C %CI_BUILD_TYPE% -V -E piper
ctest -V -E piper