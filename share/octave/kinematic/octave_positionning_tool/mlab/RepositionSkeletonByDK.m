%function RepositionSkeletonByDK
%RepositionSkeletonbyDDK.m reposition the skeleton in a posture defined by a
%set of joint angles
%
% 1) Load the predefined body structure
% 2) Load the predefined kinematic model
% 3) Load the dimensions of the articulated model (dim) 
% 4) Load the joint angles
% 5) Position the skelon in the GCS
% 6) Visualize the skeleton
%
% Input: 
% - body structure, 
% - kinematic model, 
% - dimensions of the articulated model
% Output: 
% - visualisation of the new position of the articlated model
%
%   Authors: Xuguang Wang (UCBL/IFSTTAR), Guillaume Pacquaut (UCBL)
%   Creation: 2016-05-09
%


%-- define path
%Racine='C:\Users\wang.PBRO-14-031\Documents\MATLAB\Guillaume\';
Racine='D:\pacquaut\Documents\octave_positionning_tool\';
RepMlab=[Racine 'mlab\'];
RepStl=[Racine 'Data\Templates\Scan\'];
RepModel=[RepMlab 'kinematic\'];
RepRPx=[Racine 'Data\RPx\'];


%--add path
addpath([RepMlab 'loadsave\']); 
addpath([RepMlab 'kinematic\']); 

%--subject to be visualized
Subject='CCTs635'; ext='.bin.stl';

% Steps 1 & 2: read the kinematic model and body structure
%--read the kinematic model
model=loadXml([RepModel 'piper_model_test.xml']);

%---define the body structure
%Body=BodyStructure; 
Body=loadXml([RepModel 'Piper.DefaultBodyStructure.xml']);
ListOfSegments = fieldnames(Body);

%--load the dimensions of the articulated model
file=[RepRPx 'CCTs635_24_vertebrae\CCTs635.piperDimensions.mat'];
%file=[RepRPx Subject '\' Subject '.ramsisDimensions.mat'];
load(file,'dim');


%--read a new posture 
%file=[RepRPx Subject '\' 'CCTs635.L5S1Flexion30.rmr'];
%file=[RepRPx Subject '\Reconstrcution\' 'CCTs635_ALs_seating.rmr'];
file=[RepRPx 'CCTs635_24_vertebrae\Reconstrcution\CCTs635_ALs_seating.rmr'];
angrmr=loadrmr(file);

%--calculate 4*4 passage matrice for the present model, which is used to
%put all local coordinates of skeleton into global coordinate system
ToG=reconst_mvt(model,dim,angrmr);

%--new position of all segments in the global coordinate system and
%visualize
% CurrentListOfSegments={'Pelvis','Thigh_R','Leg_R',...
%                        'Thigh_L','Leg_L',...
%                        'Spine1','Spine2','Spine3',...
%                        'Clavicle_R','Arm_R','Forearm_R',...
%                        'Clavicle_L','Arm_L','Forearm_L'};
     
CurrentListOfSegments={'Pelvis','Thigh_R','Leg_R',...
                       'Thigh_L','Leg_L',...
                       'Lumbar_L5','Lumbar_L4','Lumbar_L3','Lumbar_L2','Lumbar_L1',...
                       'Thoracic_T12','Thoracic_T11',...
                       'Thoracic_T10','Thoracic_T09','Thoracic_T08','Thoracic_T07','Thoracic_T06','Thoracic_T05',...
                       'Thoracic_T04','Thoracic_T03','Thoracic_T02','Thoracic_T01','Cervical_C7',...
                       'Cervical_C6','Cervical_C5','Cervical_C4','Cervical_C3','Cervical_C2','Cervical_C1',...
                       'Clavicle_R','Arm_R','Forearm_R',...
                       'Clavicle_L','Arm_L','Forearm_L'};


VisualizeSkeleton(CurrentListOfSegments,dim,ToG);

%--read the scan posture and visualize
%file=[RepRPx Subject '\' 'CCTs635.ScanPosture.rmr'];
file=[RepRPx 'CCTs635_24_vertebrae\CCTs635.ScanPosture.rmr'];
angrmr=loadrmr(file);

%--calculate 4*4 passage matrice for the present model, which is used to
%put all local coordinates of skeleton into global coordinate system
ToG=reconst_mvt(model,dim,angrmr);
Color=[0.7 0.7 0.7];
hold on;
VisualizeSkeleton(CurrentListOfSegments,dim,ToG,Color);


%end
