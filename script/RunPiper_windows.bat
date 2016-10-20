@echo off
cd Octave
octavePathSetter.exe share\octave\template_octave_packages share\octave\octave_packages "%cd%"
cd ..
set DEMODIR=%cd%
set PATH=%DEMODIR%\bin\;%DEMODIR%\Python27\;%DEMODIR%\Octave\bin\;%PATH%
set PYTHONPATH=%DEMODIR%\Python27\
set PYTHONHOME=%DEMODIR%\Python27\
set PYTHONUSERBASE=%DEMODIR%\Python27\
cd %DEMODIR%\bin
piper.exe
cd \
cd %DEMODIR%