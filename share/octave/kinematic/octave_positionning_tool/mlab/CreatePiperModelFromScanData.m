function CreatePiperModelFromScanData
%CreatePiperModelFromScanData.m aims to create a Piper model from the scan data 
%
% 1) Load the skeketon in a global coordinate system 
% 2) Visualize the skeleton
% 3) Define the body coordinate systems (BCS) of each body segment accoording
% to ISB 
%    3.1) Calculate the local coordinates of the segment points
%    3.2) Save the dimensions of the articulated model (dim) 
% 4) Calculate the angles along the joint coordinate system (JCS) according to ISB
%    4.1) Save the angles in *.rmr 
% 5) Position the skelon in the scan posture 
% 6) Compare the position of the model with scan data
%
% Input: 3D full body scan data
% Output: 
% - dimensions of the articulated model (dim)
% - angles of the scan posture (*.rmr)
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
addpath([RepMlab 'Tools\']);
addpath([RepMlab 'Input\']); 
%--read the kinematic model
model=loadXml([RepModel 'piper_model_test.xml']);

%---define the body structure
%Body=BodyStructure; 
Body=loadXml([RepModel 'Piper.DefaultBodyStructure.xml']);
ListOfSegments = fieldnames(Body);

%--subject to be visualized
%Subject='CCTs635'; ext='.bin.stl';
Subject='CCTs635'; ext='.bin.stl';
%-- ALs
file=[RepStl, Subject '_PositioningLandmarks.csv'];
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

%--Steps 1 & 2
figure(1); clf; axis off;axis equal;
for iSeg=1:length(ListOfSegments)
    ListOfBones=Body.(ListOfSegments{iSeg}).Bones;
    for j=1:length(ListOfBones)
        file=[RepStl Subject '_' Body.(ListOfSegments{iSeg}).Codes{j} '_' ListOfBones{j} ext]; disp(ListOfBones{j});
        [v, f, n, c, stltitle] = stlread(file);
        Body.(ListOfSegments{iSeg}).Patch(j).faces=f;
        Body.(ListOfSegments{iSeg}).Patch(j).vertices=v;       
        hseg=patch('Faces',f,'Vertices',v);
        set(hseg,'facecolor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud');
    end
end

Q0=eye(3); Orig=[0 0 0];
hold on; visu_axe(Q0,Orig,200,'r');

%Step 3: calculate the local coordinates of the mesh points for each segment
% dim.Pelvis=Segment_Pelvis(ListofALs,ALs,Body.Pelvis);
% dim.Thigh_R=Segment_Thigh_R(ListofALs,ALs,Body.Thigh_R);
% dim.Leg_R=Segment_Leg_R(ListofALs,ALs,Body.Leg_R);
% 
% dim.Thigh_L=Segment_Thigh_L(ListofALs,ALs,Body.Thigh_L);
% dim.Leg_L=Segment_Leg_L(ListofALs,ALs,Body.Leg_L);
% 
% dim.Spine1=Segment_Spine1(ListofALs,ALs,Body.Spine1);
% dim.Spine2=Segment_Spine2(ListofALs,ALs,Body.Spine2);
% dim.Spine3=Segment_Spine3(ListofALs,ALs,Body.Spine3);
% 
% dim.Clavicle_R=Segment_Clavicle_R(ListofALs,ALs,Body.Clavicle_R);
% dim.Arm_R=Segment_Arm_R(ListofALs,ALs,Body.Arm_R);
% dim.Forearm_R=Segment_Forearm_R(ListofALs,ALs,Body.Forearm_R);
% 
% dim.Clavicle_L=Segment_Clavicle_L(ListofALs,ALs,Body.Clavicle_L);
% dim.Arm_L=Segment_Arm_L(ListofALs,ALs,Body.Arm_L);
% dim.Forearm_L=Segment_Forearm_L(ListofALs,ALs,Body.Forearm_L);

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
%                        'Lumbar_L5','Lumbar_L4','Lumbar_L3','Lumbar_L2','Lumbar_L1',...
%                        'Thoracic_T12','Thoracic_T11',...
%                        'Thoracic_T10','Thoracic_T09','Thoracic_T08','Thoracic_T07','Thoracic_T06','Thoracic_T05',...
%                        'Thoracic_T04','Thoracic_T03','Thoracic_T02','Thoracic_T01'};

for i=1:length(CurrentListOfSegments)
    Seg=CurrentListOfSegments{i};
    dim.(Seg)=feval(['Segment_' Seg],ListofALs,ALs,Body.(Seg));
end
    
%--create the dimension of the articulated model (dim)
dim.GHZ=[0 0 0]; dim1.GHZ=dim.GHZ;
%--right lower limb
dim.GHUR=dim.Pelvis.JointCenterDistal(1:3); dim1.GHUR=dim.GHUR;
dim.GKNR=dim.Thigh_R.JointCenterDistal(1:3); dim1.GKNR=dim.GKNR;
dim.GSPR=dim.Leg_R.JointCenterDistal(1:3); dim1.GSPR=dim.GSPR;
%--left lower limb
dim.GHUL=dim.Pelvis.JointCenterDistal2(1:3); dim1.GHUL=dim.GHUL;
dim.GKNL=dim.Thigh_L.JointCenterDistal(1:3); dim1.GKNL=dim.GKNL;
dim.GSPL=dim.Leg_L.JointCenterDistal(1:3); dim1.GSPL=dim.GSPL;
%--spine
dim.L5=dim.Pelvis.JointCenterDistal3(1:3); dim1.L5=dim.L5;
% dim.GBL=dim.Spine1.JointCenterDistal(1:3); dim1.GBL=dim.GBL;
% dim.GHB=dim.Spine2.JointCenterDistal(1:3); dim1.GHB=dim.GHB;
% dim.GKH=dim.Spine3.JointCenterDistal(1:3); dim1.GKH=dim.GKH;
dim.L4=dim.Lumbar_L5.JointCenterDistal(1:3); dim1.L4=dim.L4;
dim.L3=dim.Lumbar_L4.JointCenterDistal(1:3); dim1.L3=dim.L3;
dim.L2=dim.Lumbar_L3.JointCenterDistal(1:3); dim1.L2=dim.L2;
dim.L1=dim.Lumbar_L2.JointCenterDistal(1:3); dim1.L1=dim.L1;

dim.T12=dim.Lumbar_L1.JointCenterDistal(1:3); dim1.T12=dim.T12
dim.T11=dim.Thoracic_T12.JointCenterDistal(1:3); dim1.T11=dim.T11
dim.T10=dim.Thoracic_T11.JointCenterDistal(1:3); dim1.T10=dim.T10
dim.T09=dim.Thoracic_T10.JointCenterDistal(1:3); dim1.T09=dim.T09;
dim.T08=dim.Thoracic_T09.JointCenterDistal(1:3); dim1.T08=dim.T08;
dim.T07=dim.Thoracic_T08.JointCenterDistal(1:3); dim1.T07=dim.T07;
dim.T06=dim.Thoracic_T07.JointCenterDistal(1:3); dim1.T06=dim.T06;
dim.T05=dim.Thoracic_T06.JointCenterDistal(1:3); dim1.T05=dim.T05;
dim.T04=dim.Thoracic_T05.JointCenterDistal(1:3); dim1.T04=dim.T04;
dim.T03=dim.Thoracic_T04.JointCenterDistal(1:3); dim1.T03=dim.T03;
dim.T02=dim.Thoracic_T03.JointCenterDistal(1:3); dim1.T02=dim.T02;
dim.T01=dim.Thoracic_T02.JointCenterDistal(1:3); dim1.T01=dim.T01;
% 
dim.C7=dim.Thoracic_T01.JointCenterDistal(1:3); dim1.C7=dim.C7;
dim.C6=dim.Cervical_C7.JointCenterDistal(1:3); dim1.C6=dim.C6;
dim.C5=dim.Cervical_C6.JointCenterDistal(1:3); dim1.C5=dim.C5;
dim.C4=dim.Cervical_C5.JointCenterDistal(1:3); dim1.C4=dim.C4;
dim.C3=dim.Cervical_C4.JointCenterDistal(1:3); dim1.C3=dim.C3;
dim.C2=dim.Cervical_C3.JointCenterDistal(1:3); dim1.C2=dim.C2;
dim.C1=dim.Cervical_C2.JointCenterDistal(1:3); dim1.C1=dim.C1;

%--right upper limb
%dim.GSBR=dim.Spine2.JointCenterDistal2(1:3); dim1.GSBR=dim.GSBR;
dim.GSBR=dim.Thoracic_T01.JointCenterDistal2(1:3); dim1.GSBR=dim.GSBR;
dim.GSR=dim.Clavicle_R.JointCenterDistal(1:3); dim1.GSR=dim.GSR;
dim.GELR=dim.Arm_R.JointCenterDistal(1:3); dim1.GELR=dim.GELR;
dim.GHAR=dim.Forearm_R.JointCenterDistal(1:3); dim1.GHAR=dim.GHAR;
%--left upper limb
%dim.GSBL=dim.Spine2.JointCenterDistal3(1:3); dim1.GSBL=dim.GSBL;
dim.GSBL=dim.Thoracic_T01.JointCenterDistal3(1:3); dim1.GSBL=dim.GSBL;
dim.GSL=dim.Clavicle_L.JointCenterDistal(1:3); dim1.GSL=dim.GSL;
dim.GELL=dim.Arm_L.JointCenterDistal(1:3); dim1.GELL=dim.GELL;
dim.GHAL=dim.Forearm_L.JointCenterDistal(1:3); dim1.GHAL=dim.GHAL;

%--save piper defaut dimension
%file=[RepRPx Subject '\' Subject '_default.piperDimension.xml'];
file=[RepRPx 'CCTs635_24_vertebrae\CCTs635_default.piperDimension.xml'];
saveXml(dim1,file);

%---ALs used for postural driving by IK
k=0;
for i=1:length(ListofALs)
    if ~isempty(SegALs{i})
        k=k+1;
        dim.Marker(k).Name=lower(ListofALs{i});
        dim.Marker(k).BodyName=Body.(SegALs{i}).BodyName;
        dim.Marker(k).Type='user';
        %--local coordinates
        To=dim.(SegALs{i}).Toisb; Q=To(1:3,1:3); Orig=To(1:3,4);
        v1=[ALs(i).X ALs(i).Y ALs(i).Z];
        v1=v1-Orig'; LP=v1*Q;
        dim.Marker(k).LocalPosition=LP;
    end
end

%file=[RepRPx Subject '\' Subject '.ramsisDimensions.mat'];
file=[RepRPx 'CCTs635_24_vertebrae\CCTs635.piperDimensions.mat'];
save(file,'dim');

%--read the zero posture 
%file=[RepModel 'piper_zero.rmr'];
file=[RepModel 'piper_zero_24_vertebrae.rmr'];
angrmr=loadrmr(file);

r2d=180/pi;
%
%Step 4: calculate the joint angles of the scan posture 
%--right lower limb
ListOfSegments={'Pelvis','Thigh_R','Leg_R'}; 
angrmr=UpdatePosture(ListOfSegments,angrmr,dim,Q0);
%--left lower limb
ListOfSegments={'Pelvis','Thigh_L','Leg_L'};
angrmr=UpdatePosture(ListOfSegments,angrmr,dim,Q0);
%--spine 
%ListOfSegments={'Pelvis','Spine1','Spine2','Spine3'};

%ListOfSegments={'Pelvis','Lumbar_L5','Lumbar_L4','Lumbar_L3','Lumbar_L2','Lumbar_L1'};
% 
ListOfSegments={'Pelvis','Lumbar_L5','Lumbar_L4','Lumbar_L3','Lumbar_L2','Lumbar_L1','Thoracic_T12','Thoracic_T11',...
                       'Thoracic_T10','Thoracic_T09','Thoracic_T08','Thoracic_T07','Thoracic_T06','Thoracic_T05',...
                       'Thoracic_T04','Thoracic_T03','Thoracic_T02','Thoracic_T01',...
                       'Cervical_C7','Cervical_C6','Cervical_C5','Cervical_C4','Cervical_C3','Cervical_C2','Cervical_C1'};
angrmr=UpdatePosture(ListOfSegments,angrmr,dim,Q0);
%--right upper limb
%Q0=dim.Spine2.Toisb(1:3,1:3);
Q0=dim.Thoracic_T01.Toisb(1:3,1:3);
ListOfSegments={'Clavicle_R','Arm_R','Forearm_R'};
angrmr=UpdatePosture(ListOfSegments,angrmr,dim,Q0);
%--left upper limb
ListOfSegments={'Clavicle_L','Arm_L','Forearm_L'};
angrmr=UpdatePosture(ListOfSegments,angrmr,dim,Q0);

%--save scan posture
%file=[RepRPx Subject '\' Subject '.ScanPosture.rmr'];
file=[RepRPx 'CCTs635_24_vertebrae\CCTs635.ScanPosture.rmr'];
savermr(angrmr,file);

%Step 5: position the skeleton model in the scan posture
%--calculate 4*4 passage matrice for the present model, which is used to
%put all local coordinates of skeleton into global coordinate system
ToG=reconst_mvt(model,dim,angrmr);

%Step 6: compare the all segments in the global coordinate system with scan data
%
for iSeg=1:length(CurrentListOfSegments)
    SegName=CurrentListOfSegments{iSeg};
    JointName=dim.(SegName).RamsisPointProximal;
    To=ToG.(JointName);Q=To(1:3,1:3);t=To(1:3,4);
    mesh=dim.(SegName).Patch;
    for j=1:length(mesh)
        f=mesh(j).faces;
        v=mesh(j).vertices;
        for j=1:size(v,1)
            v1=v(j,:)*Q'+t'; %(Q*v(j,:)')'
            v(j,:)=v1;
        end
        hseg=patch('Faces',f,'Vertices',v);
        set(hseg,'facecolor',[1 1 0],'EdgeColor','none','facelighting','Gouraud');
    end    
end
    
end
