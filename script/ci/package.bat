:: make package
echo "PACKAGE_START"
cd %WORKSPACE%\build
del *.zip
devenv Piper.sln /Build Release /Project PACKAGE
dir "C:\Jenkins\workspace\build-Windows7-64bit\build"
cd ..
cd %WORKSPACE%\build\_CPack_Packages\win64\ZIP\
dir "C:\Jenkins\workspace\build-Windows7-64bit\_CPack_Packages\win64\ZIP"
move *.zip c:\Users\ci\Pydio\Piper
cd %WORKSPACE%\build
del *.zip
dir "c:\Users\ci\Pydio\Piper"
echo "PACKAGE_END"
