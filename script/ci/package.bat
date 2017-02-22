:: make package
cd %WORKSPACE%\build
devenv Piper.sln /Build Release /Project package
copy *.zip c:/Users/ci/Pydio/Piper
