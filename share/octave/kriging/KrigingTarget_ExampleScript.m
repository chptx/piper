arg_list = argv();

% close all
% clear all
% clc
% 

ControlPointSetName = arg_list{1}; 
CurrentAge = arg_list{2}; 
TargetAge = arg_list{3}; 
UnitAge = arg_list{4}; 
InputPointFile = arg_list{5}; 
OutputPointFile = arg_list{6}; 


%% Uncomment for GUI checking
%ControlPointSetName = 'tutu' 
%CurrentAge = 6; 
%TargetAge = 3; 
%UnitAge = 'year'; 
%currentdir = pwd; % Because Octave has bugs concerning relative paths...
%InputPointFile = [currentdir '\KrigingTarget_ControlPointData.txt'];
%OutputPointFile = [currentdir '\KrigingTarget_ControlPointData_output.txt'];

pkg load io

InputCP = dlmread(InputPointFile, " ");
ScaleFactor = TargetAge(1) / CurrentAge(1);

OutputPoint = InputCP;
OutputPoint(:,2:4) = OutputPoint(:,2:4)*ScaleFactor(1)

dlmwrite(OutputPointFile, OutputPoint, " ");