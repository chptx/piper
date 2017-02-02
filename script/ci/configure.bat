call "C:\Program Files (x86)\Microsoft Visual Studio 12.0\VC\vcvarsall.bat" amd64
:: configure
if not exist %WORKSPACE%\build mkdir %WORKSPACE%\build
cd %WORKSPACE%\build
::set PATH=%PATH%
if not defined CI_BUILD_TYPE set CI_BUILD_TYPE="Release"
cmake -D CMAKE_BUILD_TYPE=%CI_BUILD_TYPE% -D PIPER_PACKAGE_DIR=C:\Lib -D OCTAVE_ROOT_DIR=C:\Octave\Octave-4.0.3 -D PYTHON_DEBUG_LIBRARY=C:\Lib\Python27\debug\python27_d.lib -G "Visual Studio 12 2013 Win64" ..\src\

