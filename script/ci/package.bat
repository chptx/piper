:: make package
cd %WORKSPACE%\build
del *.zip
devenv Piper.sln /Build Release /Project PACKAGE
move *.zip c:\Users\ci\Pydio\Piper
