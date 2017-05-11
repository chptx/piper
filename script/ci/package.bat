:: make package
cd %WORKSPACE%\build
del *.zip
devenv Piper.sln /Build Release /Project PACKAGE
cd ..
cd %WORKSPACE%\build\_CPack_Packages\win64\ZIP
move *.zip c:\Users\ci\Pydio\Piper
cd %WORKSPACE%\build
del *.zip
dir "%WORKSPACE%\build\_CPack_Packages\win64\ZIP"
dir "c:\Users\ci\Pydio\Piper"