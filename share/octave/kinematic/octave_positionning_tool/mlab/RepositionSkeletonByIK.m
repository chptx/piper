%function RepositionSkeletonByIK
%RepositionSkeletonbyDDK.m reposition the skeleton in a posture defined by a
%set of the desired position of some ALs (targets)
%
% 1) Load the predefined body structure
% 2) Load the predefined kinematic model
% 3) Load the dimensions of the articulated model (dim) 
% 4) Load the targets
% 5) Calculate the joint angles by IK and save the angles
% 6) Position the skelon in the GCS
% 7) Visualize the skeleton
%
% Input: 
% - body structure, 
% - kinematic model, 
% - dimensions of the articulated model
% - targets
% Output: 
% - joint angles of the desired posture
% - visualisation of the new position of the articlated model
%
%   Authors: Xuguang Wang (UCBL/IFSTTAR), Guillaume Pacquaut (UCBL)
%   Creation: 2016-05-18
%


%-- define path
%Racine='C:\Users\wang.PBRO-14-031\Documents\MATLAB\Guillaume\';
Racine='D:\pacquaut\Documents\octave_positionning_tool\';
%Racine='D:\pacquaut\Piper\build\bin\share\octave\test\octave_positionning_tool\mlab\';
%Racine='D:\pacquaut\Piper\piper\share\octave\test\octave_positionning_tool\';
RepMlab=[Racine 'mlab\'];
RepStl=[Racine 'Data\Templates\Scan\'];
RepModel=[RepMlab 'kinematic\'];
RepRPx=[Racine 'Data\RPx\'];
RepTarget=[Racine 'Data\Templates\Seated\'];
RepTargets=[RepRPx 'CCTs635\Targets\']

%--add path
addpath([RepMlab 'loadsave\']); 
addpath([RepMlab 'kinematic\']); 
addpath([RepMlab 'IK\']); 

%--subject to be visualized
Subject='CCTs635'; ext='.bin.stl';

% Steps 1 & 2: read the kinematic model and body structure
%--read the kinematic model
model=loadXml([RepModel 'piper_model_test.xml']);


%---define the body structure
Body=BodyStructure; 
ListOfSegments = fieldnames(Body);

%--load the dimensions of the articulated model
file=[RepRPx 'CCTs635_24_vertebrae\CCTs635.piperDimensions.mat'];
load(file,'dim');

%--read the target points
file=[RepTarget, Subject '_ALs_seating.csv'];
ALs=loadTabCsv(file);
ListofALs={ALs.NAME}; 
BoneALs={ALs.BONE};
%--identify the segments corresponding to ALs 
SegALs=cell(length(BoneALs),1);
for i=1:length(BoneALs)
    kompt=0;
    while isempty(SegALs{i})&&kompt<length(ListOfSegments)
        kompt=kompt+1;
        Seg=ListOfSegments{kompt};
        if ~isempty(find(strcmpi(Body.(Seg).Bones,BoneALs{i}(15:end))))
            SegALs{i}=Seg;
        end
    end
end


pathstr = RepRPx;
%--------------------------------------------------------------------------
f=[RepRPx 'All.ReconstitutionList.xml'];
CM = loadXml(f);

ManF=[RepRPx CM.CapturedMotions.ManikinFile];
dim=load_dim(model,ManF);

f=[RepRPx 'All.CommandTable.xml'];
Cmd = loadXml(f);
    
f=[RepRPx 'All.MarkerDefinition.xml'];
Marker = loadXml(f);
    
f=[RepTargets Subject '_ALs_seating.csv'];
ALs=loadTabCsv(f);

param(1)=1;
param(2)=0;

%lecture des variables
CTF=fullfile(pathstr,CM.CapturedMotions.CapturedTrajectoryFile);
ManF=fullfile(pathstr,CM.CapturedMotions.ManikinFile);
    fprintf(1,'Lecture sujet\n');
    [bid,bid2,ext] = fileparts(ManF);
if length(ManF)>15 && isequal(ManF(end-15:end),'.epopulation.xml'),
  pop=loadEpopulation(ManF);
  dim=load_dim(model,fullfile(bid,pop.File));
else dim=load_dim(model,ManF);
end,

% creation de la variable trajectory (cibles)
[nFrames,OutTrj]=csv2Trajectory(model,dim,CTF,param(1));

RefPostDir=[RepRPx 'ReferencePosture\'];

% creation de la variable MCommandTable
refKF=struct('FrameName',{'Initial' 'Final'},'Value',{1 nFrames});
iniCmtbF=fullfile(pathstr,CM.CapturedMotions.ExperimentData.CommandTableFile);
OutCmtb=CreateCommandTable(...
  model,refKF,OutTrj,'',RefPostDir,iniCmtbF,[],ManF,0,[]);

% calcul des angles � partir des contraintes
%[angsim,outConv,angref]=adaptMvt2Const(model,dim, [], OutCmtb,'Reconstitution');
[angsim,outConv,angref]=adaptMvt2Const_new(model,dim, [], OutCmtb,'Reconstitution');
angsim=checkMissingMarker(model,angsim,angref,OutCmtb);

FichOutMvt  = fullfile(pathstr,CM.CapturedMotions.ProcessedDataFile.Movement);
if exist(fileparts(FichOutMvt))~=7, mkFullDir(FichOutMvt); end,

angsim=copyRmrVal(angsim,'structVal');
if ~(angsim.nFrames==1 | param(2)==0),
  %filtrage a n Hz
  if isfield(angsim,'matGhz'), angsim.matGhz=filtrage3(angsim.matGhz,50/param(1),param(2));
  elseif isfield(angsim,'matOrig'), angsim.matOrig=filtrage3(angsim.matOrig,50/param(1),param(2));
  end,
  angsim.matAng=filtrage3(angsim.matAng,50/param(1),param(2));
end,
  angsim=copyRmrVal(angsim,'matVal');
angsim=testButees(model,angsim);

% on interpole le mouvement entre les frames reconstruites
if param(1)~=1,
  jts=fieldnames(model.kinematic);
  for ijt=1:length(jts),
    ddls=fieldnames(angsim.(jts{ijt}));
    for idd=1:length(ddls),
      Data=angsim.(jts{ijt}).(ddls{idd});
      DataOut=interp1(1:length(Data),Data,1:1/param(1):length(Data));
      angsim.(jts{ijt}).(ddls{idd})=DataOut;
    end, %idd
  end, %ijt

  nFrOut=length(DataOut);
  angsim.frame=[1:nFrOut]';
  angsim.interFrm=zeros(nFrOut,1);
  angsim.sightLine=500*ones(nFrOut,1);
  angsim.nFrames=nFrOut;
  if isfield(angsim,'matAng'), angsim=rmfield(angsim,'matAng'); end,
  if isfield(angsim,'matGhz'), angsim=rmfield(angsim,'matGhz'); end,
  if isfield(angsim,'matOrig'), angsim=rmfield(angsim,'matOrig'); end,
end,

%sauvegarde des donn�es
if isfield(CM,'ManikinGender'),
  angsim=setFormatRmr(angsim , 'gender' , lower(CM.ManikinGender));
end,
disp('Sauvegarde du mouvement genere : '); disp(FichOutMvt);
save_mvt(model,angsim,FichOutMvt);

file=[RepRPx 'CCTs635_24_vertebrae\CCTs635.ScanPosture.rmr'];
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


% %--------------------------------------------------------------------------
CurrentListOfSegments={'Pelvis','Thigh_R','Leg_R',...
                       'Thigh_L','Leg_L',...
                       'Lumbar_L5','Lumbar_L4','Lumbar_L3','Lumbar_L2','Lumbar_L1',...
                       'Thoracic_T12','Thoracic_T11',...
                       'Thoracic_T10','Thoracic_T09','Thoracic_T08','Thoracic_T07','Thoracic_T06','Thoracic_T05',...
                       'Thoracic_T04','Thoracic_T03','Thoracic_T02','Thoracic_T01','Cervical_C7',...
                       'Cervical_C6','Cervical_C5','Cervical_C4','Cervical_C3','Cervical_C2','Cervical_C1',...
                       'Clavicle_R','Arm_R','Forearm_R',...
                       'Clavicle_L','Arm_L','Forearm_L'};
% CurrentListOfSegments={'Pelvis','Thigh_R','Leg_R',...
%                        'Thigh_L','Leg_L',...
%                        'Spine1','Spine2','Spine3',...
%                        'Clavicle_R','Arm_R','Forearm_R',...
%                        'Clavicle_L','Arm_L','Forearm_L'};

%--read the scan posture and visualize
%file=[RepRPx Subject '\' 'CCTs635.ScanPosture.rmr'];
% file=[RepRPx 'CCTs635_24_vertebrae\CCTs635.ScanPosture.rmr'];
% angrmr=loadrmr(file);

file=[RepRPx 'CCTs635_24_vertebrae\Reconstrcution\CCTs635_ALs_seating.rmr'];
angrmr=loadrmr(file);

%--calculate 4*4 passage matrice for the present model, which is used to
%put all local coordinates of skeleton into global coordinate system
ToG=reconst_mvt(model,dim,angrmr);
Color=[0.7 0.7 0.7];
hold on;
VisualizeSkeleton(CurrentListOfSegments,dim,ToG,Color);


%end
