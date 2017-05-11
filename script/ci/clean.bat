:: clean build
echo "CLEAN_START"
cd %WORKSPACE%\build
devenv Piper.sln /Clean Release 
echo "CLEAN_END"
