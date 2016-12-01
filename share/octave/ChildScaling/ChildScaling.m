%
% close all
% clear all
% clc
 
arg_list = argv();

age = str2double(arg_list{1}); 
targetAge = str2double(arg_list{2}); 
targetFile = arg_list{3}; 
InputPointFile = arg_list{4}; 
OutputPointFile = arg_list{5};
jar1 = arg_list{6}; 
jar2 = arg_list{7}; 

%% Uncomment for GUI checking
%age = 6;
%targetFile = 'J:\child_scaling\target_example.ptt';
%InputPointFile = 'J:\child_scaling\controlpointsSource.txt';
%OutputPointFile = 'J:\child_scaling\controlpointsTarget.txt';
%jar1 = 'D:\Users\Wan\DevCpp\01-PIPER\piper\piper-exe2\share\octave\xerces-2_11_0\xercesImpl.jar'; 
%jar2 = 'D:\Users\Wan\DevCpp\01-PIPER\piper\piper-exe2\share\octave\xerces-2_11_0\xml-apis.jar'; 



% add java path for octave xml parser
%javaaddpath(jar1);
%javaaddpath(jar2);

% get target age
%[TargetAge]=getTarget(targetFile, 'Age');
TargetAge.AGE=targetAge

% get AnthropometricLength targets
%[TargetAnthropometricLength]=getTarget(targetFile, 'AnthropometricLength');

% define AnthropometricLength on child6YO uing GEBOD regression and age
AnthropometricLength.('HEAD_LENGTH') = interp1([1.5 3 6],[169.5 178 182],age);
AnthropometricLength.('HEAD_BREADTH') = interp1([1.5 3 6],[129 136 139.5],age);
AnthropometricLength.('SEATED_HEIGHT') = interp1([1.5 3 6],[505 552 631],age);
AnthropometricLength.('HEAD_TO_CHIN_HEIGHT') = interp1([1.5 3 6],[158.9 170.2 183.6],age);
AnthropometricLength.('BUTTOCK_DEPTH') = interp1([1.5 3 6],[127.5 143.6 171.6],age);
AnthropometricLength.('HIP_BREADTH_STANDING') = interp1([1.5 3 6],[169 191 216.5],age);
AnthropometricLength.('WAIST_DEPTH') = interp1([1.5 3 6],[138 146.5 150.7],age);
AnthropometricLength.('WAIST_BREADTH') = interp1([1.5 3 6],[145 156.5 176.5],age);
AnthropometricLength.('CHEST_DEPTH') = interp1([1.5 3 6],[120.5 129 144],age);
AnthropometricLength.('CHEST_BREADTH') = interp1([1.5 3 6],[154.5 167 186.5],age);
AnthropometricLength.('SHOULDER_BREADTH') = interp1([1.5 3 6],[217 236.5 269.5],age);
AnthropometricLength.('SHOULDER_TO_ELBOW_LENGTH') = interp1([1.5 3 6],[162.5 193 235],age);
AnthropometricLength.('FOREARM-HAND_LENGTH') = interp1([1.5 3 6],[215.5 253 302.5],age);
AnthropometricLength.('ELBOW_CIRCUMFERENCE') = interp1([1.5 3 6],[132.4 147.6 171.6],age);
AnthropometricLength.('BICEPS_CIRCUMFERENCE') = interp1([1.5 3 6],[131.5 146.6 174.6],age);
AnthropometricLength.('FOREARM_CIRCUMFERENCE') = interp1([1.5 3 6],[138.3 151.5 170.6],age);
AnthropometricLength.('WRIST_CIRCUMFERENCE') = interp1([1.5 3 6],[102 110.2 121.7],age);
AnthropometricLength.('KNEE_HEIGHT_SEATED') = interp1([1.5 3 6],[230 281.5 349.5],age);
AnthropometricLength.('KNEE_CIRCUMFERENCE') = interp1([1.5 3 6],[212.9 241 290.4],age);
AnthropometricLength.('THIGH_CIRCUMFERENCE') = interp1([1.5 3 6],[251.1 284.3 346.3],age);
AnthropometricLength.('UPPER_LEG_CIRCUMFERENCE') = interp1([1.5 3 6],[226 258.2 307.4],age);
AnthropometricLength.('CALF_CIRCUMFERENCE') = interp1([1.5 3 6],[178.5 200.7 231.5],age);
AnthropometricLength.('ANKLE_CIRCUMFERENCE') = interp1([1.5 3 6],[130.5 144.6 160.7],age);
AnthropometricLength.('FOOT_BREADTH') = interp1([1.5 3 6],[53 62 72.8],age);
AnthropometricLength.('FOOT_LENGTH') = interp1([1.5 3 6],[126.5 151.5 181.6],age);
AnthropometricLength.('NECK_CIRCUMFERENCE') = interp1([1.5 3 6],[219.5 238.5 260],age);

TargetAnthropometricLength.('HEAD_LENGTH') = interp1([1.5 3 6],[169.5 178 182],TargetAge.AGE);
TargetAnthropometricLength.('HEAD_BREADTH') = interp1([1.5 3 6],[129 136 139.5],TargetAge.AGE);
TargetAnthropometricLength.('SEATED_HEIGHT') = interp1([1.5 3 6],[505 552 631],TargetAge.AGE);
TargetAnthropometricLength.('HEAD_TO_CHIN_HEIGHT') = interp1([1.5 3 6],[158.9 170.2 183.6],TargetAge.AGE);
TargetAnthropometricLength.('BUTTOCK_DEPTH') = interp1([1.5 3 6],[127.5 143.6 171.6],TargetAge.AGE);
TargetAnthropometricLength.('HIP_BREADTH_STANDING') = interp1([1.5 3 6],[169 191 216.5],TargetAge.AGE);
TargetAnthropometricLength.('WAIST_DEPTH') = interp1([1.5 3 6],[138 146.5 150.7],TargetAge.AGE);
TargetAnthropometricLength.('WAIST_BREADTH') = interp1([1.5 3 6],[145 156.5 176.5],TargetAge.AGE);
TargetAnthropometricLength.('CHEST_DEPTH') = interp1([1.5 3 6],[120.5 129 144],TargetAge.AGE);
TargetAnthropometricLength.('CHEST_BREADTH') = interp1([1.5 3 6],[154.5 167 186.5],TargetAge.AGE);
TargetAnthropometricLength.('SHOULDER_BREADTH') = interp1([1.5 3 6],[217 236.5 269.5],TargetAge.AGE);
TargetAnthropometricLength.('SHOULDER_TO_ELBOW_LENGTH') = interp1([1.5 3 6],[162.5 193 235],TargetAge.AGE);
TargetAnthropometricLength.('FOREARM-HAND_LENGTH') = interp1([1.5 3 6],[215.5 253 302.5],TargetAge.AGE);
TargetAnthropometricLength.('ELBOW_CIRCUMFERENCE') = interp1([1.5 3 6],[132.4 147.6 171.6],TargetAge.AGE);
TargetAnthropometricLength.('BICEPS_CIRCUMFERENCE') = interp1([1.5 3 6],[131.5 146.6 174.6],TargetAge.AGE);
TargetAnthropometricLength.('FOREARM_CIRCUMFERENCE') = interp1([1.5 3 6],[138.3 151.5 170.6],TargetAge.AGE);
TargetAnthropometricLength.('WRIST_CIRCUMFERENCE') = interp1([1.5 3 6],[102 110.2 121.7],TargetAge.AGE);
TargetAnthropometricLength.('KNEE_HEIGHT_SEATED') = interp1([1.5 3 6],[230 281.5 349.5],TargetAge.AGE);
TargetAnthropometricLength.('KNEE_CIRCUMFERENCE') = interp1([1.5 3 6],[212.9 241 290.4],TargetAge.AGE);
TargetAnthropometricLength.('THIGH_CIRCUMFERENCE') = interp1([1.5 3 6],[251.1 284.3 346.3],TargetAge.AGE);
TargetAnthropometricLength.('UPPER_LEG_CIRCUMFERENCE') = interp1([1.5 3 6],[226 258.2 307.4],TargetAge.AGE);
TargetAnthropometricLength.('CALF_CIRCUMFERENCE') = interp1([1.5 3 6],[178.5 200.7 231.5],TargetAge.AGE);
TargetAnthropometricLength.('ANKLE_CIRCUMFERENCE') = interp1([1.5 3 6],[130.5 144.6 160.7],TargetAge.AGE);
TargetAnthropometricLength.('FOOT_BREADTH') = interp1([1.5 3 6],[53 62 72.8],TargetAge.AGE);
TargetAnthropometricLength.('FOOT_LENGTH') = interp1([1.5 3 6],[126.5 151.5 181.6],TargetAge.AGE);
TargetAnthropometricLength.('NECK_CIRCUMFERENCE') = interp1([1.5 3 6],[219.5 238.5 260],TargetAge.AGE);

%AnthropometricLength.('STANDING_HEIGHT') = 1146;
%AnthropometricLength.('SHOULDER_HEIGHT') =909;
%AnthropometricLength.('SHOULDER_CIRCUMFERENCE') =222.3;
%AnthropometricLength.('WAIST_HEIGHT') =666.6;
%AnthropometricLength.('SEATED_HEIGHT') =631;
%AnthropometricLength.('HEAD_LENGTH') =182;
%AnthropometricLength.('HEAD_BREADTH') =139.5;
%AnthropometricLength.('HEAD_TO_CHIN_HEIGHT') =183.6;
%AnthropometricLength.('NECK_CIRCUMFERENCE') =260;
%AnthropometricLength.('SHOULDER_BREADTH') =269.5;
%AnthropometricLength.('CHEST_DEPTH') =144;
%AnthropometricLength.('CHEST_BREADTH') =186.5;
%AnthropometricLength.('WAIST_DEPTH') =150.7;
%AnthropometricLength.('WAIST_BREADTH') =176.5;
%AnthropometricLength.('BUTTOCK_DEPTH') =171.6;
%AnthropometricLength.('HIP_BREADTH_STANDING') =216.5;
%AnthropometricLength.('SHOULDER_TO_ELBOW_LENGTH') =235;
%AnthropometricLength.('FOREARM-HAND_LENGTH') =302.5;
%AnthropometricLength.('BICEPS_CIRCUMFERENCE') =174.6;
%AnthropometricLength.('ELBOW_CIRCUMFERENCE') =171.6;
%AnthropometricLength.('FOREARM_CIRCUMFERENCE') =170.6;
%AnthropometricLength.('WRIST_CIRCUMFERENCE') =121.7;
%AnthropometricLength.('KNEE_HEIGHT_SEATED') =349.5;
%AnthropometricLength.('THIGH_CIRCUMFERENCE') =346.3;
%AnthropometricLength.('UPPER_LEG_CIRCUMFERENCE') =307.4;
%AnthropometricLength.('KNEE_CIRCUMFERENCE') =290.4;
%AnthropometricLength.('CALF_CIRCUMFERENCE') =231.5;
%AnthropometricLength.('ANKLE_CIRCUMFERENCE') =160.7;

% get source control point
ControlPoints = dlmread(InputPointFile, " ");
% compute tatget point
ControlPointsTarget = ChildScaling_compute(ControlPoints,age,AnthropometricLength, TargetAge.AGE, TargetAnthropometricLength);
%write outputfile
dlmwrite(OutputPointFile, ControlPointsTarget(:,2:4), " "); 


