function MainLMsDrivingPosture = RepositionSkeletonByDK(sbj)
% RepositionSkeletonByDK drives the kinematic model to a target posture using defined joint angles
%Input:
% - Piper articumated skeleton model in txt (user-defined)
% - Joint angles of the target posture (*.csv)
% Output:
% - Anatomical landmarks coordinates in local and global coordinate systems
%   of the target posture (sbj.ScannedPosture.LMs.csv)

Subject = sbj;
%-- define path
Scripts = [cd('..'), '\'];
Path_Main = [pwd(),'\'];
cd(Scripts)
Path_Out=[Path_Main 'Output\'];
Path_Model=[Path_Main 'Input\ModelStructure\'];

%--add path
addpath([Scripts 'Segments\']);
addpath([Scripts 'LCS\']);
addpath([Scripts 'Tools\']);

% Steps 1 & 2: read the kinematic model and body structure
%--read the kinematic model
load('-text',[Path_Model 'Piper.Model.txt'],'model')
Right_Side = 0;

ListOfJoints = fieldnames(model.Kinematic);
%--load the dimensions of the articulated model
file=[Path_Out Subject '\' Subject '.Dimensions.mat'];
load(file,'dim');

file=[Path_Out Subject '\' Subject '.Body.mat'];
load(file,'ske');

%--read a new posture
file=[Path_Model 'DrivingPosture.JointAngles.csv'];
[tempPos,Aheading,A]=myCSVread(file,1,',');
[temp,Aheading,A]=myCSVread(file,3,',');

angles.(tempPos{1,1}).x = str2num(tempPos{1,2});
angles.(tempPos{1,1}).y = str2num(tempPos{1,3});
angles.(tempPos{1,1}).z = str2num(tempPos{1,4});

for i = 1:size(temp,1)
    angles.(temp{i,1}).rx = str2num(temp{i,2});
    angles.(temp{i,1}).ry = str2num(temp{i,3});
    angles.(temp{i,1}).rz = str2num(temp{i,4});
end

ToG=reconstract(model,dim,angles);

file=[Path_Out Subject '\' Subject '.DrivingPosture.LMs.csv'];
LMs_Final = LandMarksPosition(dim,ske,ToG,file);
copyfile(file,[Path_Out,'\LMs']);