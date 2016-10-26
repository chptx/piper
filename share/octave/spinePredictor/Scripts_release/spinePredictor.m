arg_list = argv();

systemPath = arg_list{1};
srcposture = str2double(arg_list{2});
trgtposture = str2double(arg_list{3});
alpha = str2double(arg_list{4});
outdirusr = arg_list{5};
alignChoice = arg_list{6}; % 0 or 1
gravVector = arg_list{7}; % [x,y,z] format

pkg load io
printf (" %s\n", arglist{7});

%% Uncomment for GUI checking
% close all
% clear all
% clc
% srcposture = 1;     
% trgtposture = 5;    
% alpha = 0;
% currentdir = pwd; % Because Octave has bugs concerning relative paths...
% systemPath = [currentdir '\..\ReferenceSpine\CS.dat'];
% outdirusr = [currentdir '\..\TransformedSpine\']; % Output directory path for the transformed/positioned spine.
% alignChoice = 1;
% gravVector = [0 -0.2 -0.8];

%%
[systemref, splineref, splineParameters, systemsacr, systemc0] = initialPositioning_light_wp3(systemPath);
spineTransformationcs_wp3(srcposture, trgtposture, alpha, systemref, systemsacr, systemc0, splineref, splineParameters, outdirusr, alignChoice, gravVector);