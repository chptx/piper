:: make package
echo "PACKAGE_START"
cd %WORKSPACE%\build
del *.zip
dir "C:\Jenkins\workspace\build-Windows7-64bit\build\_CPack_Packages\win64\ZIP\"
del C:\Jenkins\workspace\build-Windows7-64bit\build\_CPack_Packages\win64\ZIP\*.zip
devenv Piper.sln /Build Release /Project PACKAGE
dir "C:\Jenkins\workspace\build-Windows7-64bit\build"
cd ..
cd %WORKSPACE%\install
dir "C:\Jenkins\workspace\build-Windows7-64bit\build"
move *.zip c:\Users\ci\Pydio\Piper
dir "C:\Jenkins\workspace\build-Windows7-64bit\build"
echo "PACKAGE_END"
