:: make package
cd %WORKSPACE%\build
devenv Piper.sln /Build Release /Project package

"C:\Program Files (x86)\PuTTY\putty.exe" -load gforge -m %WORKSPACE%\script\ci\gforge_copy_package.txt
