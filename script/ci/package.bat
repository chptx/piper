:: make package
echo "PACKAGE_START"
dir %WORKSPACE%
cd %WORKSPACE%\build
dir %WORKSPACE%
del *.zip
dir %WORKSPACE%
devenv Piper.sln /Build Release /Project PACKAGE
dir %WORKSPACE%
move *.zip c:\Users\ci\Pydio\Piper
dir %WORKSPACE%
echo "PACKAGE_END"
