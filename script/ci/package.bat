:: make package
cd %WORKSPACE%\build
devenv Piper.sln /Build Release /Project PACKAGE
copy *.zip c:\Users\ci\Pydio\Piper
