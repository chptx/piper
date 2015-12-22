@echo off
:: configure
cd %WORKSPACE%\build
call "C:\Program Files (x86)\Microsoft Visual Studio 12.0\VC\vcvarsall.bat" amd64
::set PATH=%PATH%
set CI_BUILD_TYPE = "Debug" | "Release"
::if [ -z "%CI_BUILD_TYPE%" ]; then CI_BUILD_TYPE = "Release"; fi
cmake -D CMAKE_BUILD_TYPE=CI_BUILD_TYPE -D PIPER_PACKAGE_DIR=C:\Lib -G "NMake Makefiles" ..\src\
:: build
nmake clean
nmake
:: test
del %WORKSPACE%\build\test-reports\*.xml
ctest -C Release -V