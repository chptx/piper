arg_list = argv();

% close all
% clear all
% clc
% 
% arg_list = {'../Datas/CS.dat' '../tmp/gravity.dat' '1' '5' '0.5' '../TransformedSpine/' '1'};

systemPath = arg_list{1}; % a path to a default file should be set in sofa
gravVectorPath = arg_list{2}; % a path to a default file should be set in sofa
srcposture = str2double(arg_list{3}); % a default should be set in sofa, e.g. 1 
trgtposture = str2double(arg_list{4}); % a default should be set in sofa, e.g. 3
alpha = str2double(arg_list{5}); % a default should be set in sofa, e.g. 0
outdirusr = arg_list{6}; % a default should be set in sofa
alignChoice =str2double(arg_list{7}); % default should be set to 0 in sofa

pkg load io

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
spineTransformationcs_wp3(srcposture, trgtposture, alpha, systemref, systemsacr, systemc0, splineref, splineParameters, outdirusr, gravVectorPath, alignChoice);