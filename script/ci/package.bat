:: make package
:: disk space limitation on windows VM, remove previous package
cd c:\Users\ci\Pydio\Piper
del *.zip
cd %WORKSPACE%\build
devenv Piper.sln /Build Release /Project PACKAGE
cd ..
cd %WORKSPACE%\build\_CPack_Packages\win64\ZIP
move *.zip c:\Users\ci\Pydio\Piper
