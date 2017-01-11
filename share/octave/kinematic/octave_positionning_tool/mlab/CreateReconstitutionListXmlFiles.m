%function CreateReconstitutionListXmlFiles

%-- define path
%Racine='C:\Users\wang.PBRO-14-031\Documents\MATLAB\Guillaume\';
%Racine='D:\pacquaut\Piper\piper\share\octave\test';
Racine='D:\pacquaut\Documents\octave_positionning_tool\';
RepMlab=[Racine 'mlab\'];
RepStl=[Racine 'Data\Templates\Scan\'];
RepModel=[RepMlab 'kinematic\'];
RepRPx=[Racine 'Data\RPx\'];

%--add path
addpath([RepMlab 'loadsave\']); 
%addpath([RepMlab 'model.kinematic\']); 

%--subject to be visualized
Subject='CCTs635'; ext='.bin.stl';
%printf "plop"
model.CapturedMotions{1}.MotionId='CCTs635_ALs_seating.csv';
model.CapturedMotions{1}.ManikinFile='CCTs635\Subjet\CCTs635.ramsisDimensions.mat';
model.CapturedMotions{1}.ExperimentData.CommandTableFile='All.CommandTable.xml';
model.CapturedMotions{1}.ExperimentData.MarkerDefinitionFile='All.MarkerDefinition.xml';
model.CapturedMotions{1}.CapturedTrajectoryFile='CCTs635\Targets\CCTs635_ALs_seating_vicon.csv';
model.CapturedMotions{1}.ProcessedDataFile.Movement='CCTs635\Reconstrcution\CCTs635_ALs_seating.rmr';
printf "Hello world !\n";

file=[RepRPx Subject '\' Subject '_test_reconstitutionList.xml'];
saveXml(model,file);