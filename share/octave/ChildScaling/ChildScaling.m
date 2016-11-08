arg_list = argv();

% close all
% clear all
% clc
% 

age = arg_list{1}; 
targetFile = arg_list{2}; 
InputPointFile = arg_list{3}; 
OutputPointFile = arg_list{4};
jar1 = arg_list{5}; 
jar2 = arg_list{6}; 

%% Uncomment for GUI checking
%age = 6;
%targetFile = 'J:\child_scaling\target_example.ptt';
%InputPointFile = 'J:\child_scaling\controlpointsSource.txt';
%OutputPointFile = 'J:\child_scaling\controlpointsTarget.txt';
%jar1 = 'D:\Users\Wan\DevCpp\01-PIPER\piper\piper-exe2\share\octave\xerces-2_11_0\xercesImpl.jar'; 
%jar2 = 'D:\Users\Wan\DevCpp\01-PIPER\piper\piper-exe2\share\octave\xerces-2_11_0\xml-apis.jar'; 



% add java path for octave xml parser
javaaddpath(jar1);
javaaddpath(jar2);

% get target age
[TargetAge]=getTarget(targetFile, 'Age');

% get AnthropometricLength targets
[TargetAnthropometricLength]=getTarget(targetFile, 'AnthropometricLength');

% define AnthropometricLength on child6YO
AnthropometricLength.('STANDING_HEIGHT') = 1146;
AnthropometricLength.('SHOULDER_HEIGHT') =909;
AnthropometricLength.('SHOULDER_CIRCUMFERENCE') =222.3;
AnthropometricLength.('WAIST_HEIGHT') =666.6;
AnthropometricLength.('SEATED_HEIGHT') =631;
AnthropometricLength.('HEAD_LENGTH') =182;
AnthropometricLength.('HEAD_BREADTH') =139.5;
AnthropometricLength.('HEAD_TO_CHIN_HEIGHT') =183.6;
AnthropometricLength.('NECK_CIRCUMFERENCE') =260;
AnthropometricLength.('SHOULDER_BREADTH') =269.5;
AnthropometricLength.('CHEST_DEPTH') =144;
AnthropometricLength.('CHEST_BREADTH') =186.5;
AnthropometricLength.('WAIST_DEPTH') =150.7;
AnthropometricLength.('WAIST_BREADTH') =176.5;
AnthropometricLength.('BUTTOCK_DEPTH') =171.6;
AnthropometricLength.('HIP_BREADTH_STANDING') =216.5;
AnthropometricLength.('SHOULDER_TO_ELBOW_LENGTH') =235;
AnthropometricLength.('FOREARM-HAND_LENGTH') =302.5;
AnthropometricLength.('BICEPS_CIRCUMFERENCE') =174.6;
AnthropometricLength.('ELBOW_CIRCUMFERENCE') =171.6;
AnthropometricLength.('FOREARM_CIRCUMFERENCE') =170.6;
AnthropometricLength.('WRIST_CIRCUMFERENCE') =121.7;
AnthropometricLength.('KNEE_HEIGHT_SEATED') =349.5;
AnthropometricLength.('THIGH_CIRCUMFERENCE') =346.3;
AnthropometricLength.('UPPER_LEG_CIRCUMFERENCE') =307.4;
AnthropometricLength.('KNEE_CIRCUMFERENCE') =290.4;
AnthropometricLength.('CALF_CIRCUMFERENCE') =231.5;
AnthropometricLength.('ANKLE_CIRCUMFERENCE') =160.7;
AnthropometricLength.('ANKLE_HEIGHT,OUTSIDE') =45.9;
AnthropometricLength.('FOOT_BREADTH') = 72.8;
AnthropometricLength.('FOOT_LENGTH') =181.6;

% get source control point
ControlPoints = dlmread(InputPointFile, " ");
ControlPoints(202,1)
% compute tatget point
ControlPointsTarget = ChildScaling_compute(ControlPoints,age,AnthropometricLength, TargetAge, TargetAnthropometricLength);

%write outputfile
dlmwrite(OutputPointFile, ControlPointsTarget(:,2:4), " "); 


