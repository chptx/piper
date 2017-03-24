arg_list = argv();

%  close all
%  clear all
%  clc

%% For debugging purposes
% arg_list = {'../Datas/CS.dat' '../tmp/gravity.dat' '1' '5' '0.5' '0' '0' '../TransformedSpine/' '1'}; % Test using Matlab
% octave-cli spinePredictor.m ../Datas/CS.dat ../tmp/gravity.dat 3 5 0.5 0 0 ../TransformedSpine/ 1 % Test using octave client

systemPath = arg_list{1}; % a path to a default file should be set in sofa
gravVectorPath = arg_list{2}; % a path to a default file should be set in sofa
srcposture = str2double(arg_list{3}); % a default should be set in sofa, e.g. 1 
trgtposture = str2double(arg_list{4}); % a default should be set in sofa, e.g. 3
alpha = str2double(arg_list{5}); % a default should be set in sofa, e.g. 0
latFlexTL = str2double(arg_list{6}); % default should be set to 0 in sofa. Max is 27.7 deg / -27.7 deg (Angle of thoraco-lumbar segment)
latFlexC = str2double(arg_list{7}); % default should be set to 0 in sofa. Max is 7.4 deg / -7.4 deg (Angle of cervical segment)
outdirusr = arg_list{8}; % a default should be set in sofa
alignChoice = str2double(arg_list{9}); % default should be set to 0 in sofa

% pkg install -forge io
pkg load io

%% Uncomment for GUI checking
% close all
% clear all
% clc
% srcposture = 1;     
% trgtposture = 5;    
% alpha = 0;
% latFlexTL = 0; % Max is 27.7 deg / -27.7 deg (Angle of thoraco-lumbar segment)
% latFlexC = 0; % Max is 7.4 deg / -7.4 deg (Angle of cervical segment)
% alignChoice = 1;

% currentdir = pwd; % Because Octave has bugs concerning relative paths...
% systemPath = [currentdir '\..\ReferenceSpine\CS.dat'];
% gravVectorPath = [currentdir '\..\tmp\gravity.dat']; % a path to a default file should be set in sofa
% outdirusr = [currentdir '\..\TransformedSpine\']; % Output directory path for the transformed/positioned spine.

%% Test cases
% systemPath = [currentdir '\..\Test\input_CS_T.dat']; % 'Crap' flat type Spine w/o C0 in the XZ plane, facing towards negative Zs;
% systemPath = [currentdir '\..\Test\CS_1806.dat']; % 1 type Spine close to the YZ plane (L5 in the plane), facing towards positive Ys;
% systemPath = [currentdir '\..\Test\CS_2402.dat']; % 6/5/0.8 Spine close to the YZ plane, facing towards positive Ys;
% systemPath = [currentdir '\..\Test\CS_2802_1.dat']; % reconstructed 1 type Spine in the YZ plane, facing towards positive Ys;
% systemPath = [currentdir '\..\Test\CS_2802_2.dat']; % 1/5/1.2/20/-5 Spine; 
% systemPath = [currentdir '\..\Test\CS_2802_3.dat']; % 1/5/0 Spine, rotated 30 deg left around z and 30 deg back around x from YZ plane; 
% systemPath = [currentdir '\..\Test\CS_2802_4.dat']; % 1/5/0 Spine, rotated 45 deg forward around x from YZ plane(should not be problematic);
% systemPath = [currentdir '\..\Test\CS_2802_5.dat']; % 1/5/0 Spine, rotated 45 deg right around z from YZ plane(should not be problematic);
% systemPath = [currentdir '\..\Test\CS_0603_1.dat']; % 1/5/0 Spine, rotated 90 deg right around y from YZ plane(should be problematic);
% systemPath = [currentdir '\..\Test\CS_0603_2.dat']; % 1/5/0 Spine, rotated 90 deg front around y from YZ plane(should be problematic);
% gravVectorPath = [currentdir '\..\Test\gravity.dat']; % a path to a default file should be set in sofa
% outdirusr = [currentdir '\..\Test\']; % Output directory path for the transformed/positioned spine.
% gravVector = [0 0 -1];

%%
[systemref, splineref, splineParameters, systemsacr, systemc0] = initialPositioning_light_wp3(systemPath);
t = cputime;
%% Use if accounting for lateral flexion
spineTransformationcs_wp3(srcposture, trgtposture, alpha, systemref, systemsacr, systemc0, splineref, splineParameters, outdirusr, gravVectorPath, alignChoice, latFlexTL, latFlexC);
%% Use if not accounting for lateral flexion
% spineTransformationcs_wp3(srcposture, trgtposture, alpha, systemref, systemsacr, systemc0, splineref, splineParameters, outdirusr, gravVectorPath, alignChoice);
e = cputime-t