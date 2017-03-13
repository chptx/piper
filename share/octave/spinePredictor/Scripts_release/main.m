close all
clear all
clc

%% Postural parameters
srcposture = 6;
trgtposture = 1;
alpha = 0;
latFlexTL = 20; % Max is 27.7°/-27.7° (Angle of thoraco-lumbar segment)
latFlexC = 5; % Max is 7.4°/-7.4° (Angle of cervical segment)
% sightVectorusr = [2,0.5,-1]; % Used for inverse kinematics option. Will
                               % be replaced by the specific Inverse 
                               % Kinematic tool.
% IKMODE = 2; % Used for inverse kinematics option. Will
              % be replaced by the specific Inverse 
              % Kinematic tool.

%% Path parameters
currentdir = pwd; % Because Octave has bugs concerning relative paths...
outdir1 = [currentdir '\..\ReferenceSpine\']; % Output directory path for the reference spine.
outdir2 = [currentdir '\..\TransformedSpine\']; % Output directory path for the transformed/positioned spine.

% Light scripts specific parameters
initialSystemPath = [currentdir '\..\Datas\CS.dat'];
systempath = [currentdir '\..\ReferenceSpine\CS.dat'];

% Full scripts specific parameters
initialfilepath = [currentdir '\..\Datas\InitialSpine.xlsx']; % Initial spine master file path.
referencespinefile = [currentdir '\..\ReferenceSpine\masterReferenceSpine.xlsx']; % Path to the reference spine xls master file.

%% Full Scripts
% InitialPositioning(initialfilepath,outdir1);
% spineTransformation(srcposture, trgtposture, alpha, referencespinefile,outdir2);
% spineTransformation(srcposture, trgtposture, alpha, referencespinefile,outdir2,latFlexTL,latFlexC);

%% Light Scripts
% initialPositioning_light(initialSystemPath,outdir1);
% spineTransformationcs(srcposture, trgtposture, alpha, systempath,outdir2);
% spineTransformationcs(srcposture, trgtposture, alpha, systempath,outdir2,latFlexTL,latFlexC);