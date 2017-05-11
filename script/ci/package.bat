:: make package
echo "PACKAGE_START"
dir "C:\Jenkins\workspace\build-Windows7-64bit\"
cd %WORKSPACE%\build
dir "C:\Jenkins\workspace\build-Windows7-64bit\build"
del *.zip
dir "C:\Jenkins\workspace\build-Windows7-64bit\build"
devenv Piper.sln /Build Release /Project PACKAGE
dir "C:\Jenkins\workspace\build-Windows7-64bit\build"
move *.zip c:\Users\ci\Pydio\Piper
dir "C:\Jenkins\workspace\build-Windows7-64bit\build"
echo "PACKAGE_END"
