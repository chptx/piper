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
formatspec = '%s,%f,%f,%f,';
fid = fopen(file);
tempPos = textscan(fid, formatspec, 1, 'Delimiter',',','HeaderLines',1);
temp = textscan(fid, formatspec, 'Delimiter',',','HeaderLines',1);
angles.(tempPos{1,1}{1}).x = tempPos{1,2}(1);
angles.(tempPos{1,1}{1}).y = tempPos{1,3}(1);
angles.(tempPos{1,1}{1}).z = tempPos{1,4}(1);
for i = 1:length(temp{1})
    angles.(temp{1,1}{i}).rx = temp{1,2}(i);
    angles.(temp{1,1}{i}).ry = temp{1,3}(i);
    angles.(temp{1,1}{i}).rz = temp{1,4}(i);
end
fclose(fid);

ToG=reconstract(model,dim,angles);

file=[Path_Out Subject '\' Subject '.DrivingPosture.LMs.csv'];
LMs_Final = LandMarksPosition(dim,ske,ToG,file);
copyfile(file,[Path_Out,'\LMs']);