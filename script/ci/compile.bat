:: build
echo "COMPILE_START"
cd %WORKSPACE%\build
devenv Piper.sln /Build Release /Project ALL_BUILD
echo "COMPILE_END"
