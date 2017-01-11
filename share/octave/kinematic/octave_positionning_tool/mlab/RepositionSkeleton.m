function PositionSkeleton
%PositionSkeleton.m aims to reposition a skeleton in a posture defined by a
%set of joint angles
%
% 1) Load the skeketon in a global coordinate system 
% 2) Visualize the skeleton
% 3) Define the body coordinate systems (BCS) of each body segment accoording
% to ISB 
%    3.1) Calculate the local coordinates of the segment points
%    3.2) Save the dimensions of the articulated model (dim) 
% 4) Calculate the angles along the joint coordinate system (JCS) according to ISB
%    4.1) Save the angles in *.rmr 
% 5) Reposition the skelon
% 6) Visualize the skeleton
%%%%%%
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%


%-- define path
Racine='D:\wang\Documents\boulot\contrats\Piper\';
RepMlab=[Racine 'WPs\WP2\mlab\'];
RepStl=[Racine 'Data\Templates\Scan\'];
RepModel=[RepMlab 'kinematic\'];
RepRPx=[Racine 'Data\RPx\'];


%--add path
addpath([RepMlab 'loadsave\']); 
addpath([RepMlab 'kinematic\']); 

%--read the kinematic model
model=loadXml([RepModel 'piper_model.xml']);

%---define the body structure
Body=BodyStructure; 
ListOfSegments = fieldnames(Body);

%--subject to be visualized
Subject='CCTs635'; ext='.bin.stl';

%-- ALs
file=[RepStl, Subject '_PositioningLandmarks.csv'];
ALs=loadTabCsv(file);
ListofALs={ALs.NAME};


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

%--calculate the local coordinates of the mesh points for each segment
Skeleton.Pelvis=Segment_Pelvis(ListofALs,ALs,Body.Pelvis);
Skeleton.Thigh_R=Segment_Thigh_R(ListofALs,ALs,Body.Thigh_R);
Skeleton.Leg_R=Segment_Leg_R(ListofALs,ALs,Body.Leg_R);

Skeleton.Thigh_L=Segment_Thigh_L(ListofALs,ALs,Body.Thigh_L);
Skeleton.Leg_L=Segment_Leg_L(ListofALs,ALs,Body.Leg_L);

Skeleton.Spine1=Segment_Spine1(ListofALs,ALs,Body.Spine1);
Skeleton.Spine2=Segment_Spine2(ListofALs,ALs,Body.Spine2);
Skeleton.Spine3=Segment_Spine3(ListofALs,ALs,Body.Spine3);

Skeleton.Clavicle_R=Segment_Clavicle_R(ListofALs,ALs,Body.Clavicle_R);
Skeleton.Arm_R=Segment_Arm_R(ListofALs,ALs,Body.Arm_R);
Skeleton.Forearm_R=Segment_Forearm_R(ListofALs,ALs,Body.Forearm_R);

Skeleton.Clavicle_L=Segment_Clavicle_L(ListofALs,ALs,Body.Clavicle_L);
Skeleton.Arm_L=Segment_Arm_L(ListofALs,ALs,Body.Arm_L);
Skeleton.Forearm_L=Segment_Forearm_L(ListofALs,ALs,Body.Forearm_L);

%--create the dimension of the articulated model (dim)
dim.GHZ=[0 0 0];
%--right lower limb
dim.GHUR=Skeleton.Pelvis.JointCenterDistal(1:3);
dim.GKNR=Skeleton.Thigh_R.JointCenterDistal(1:3);
dim.GSPR=Skeleton.Leg_R.JointCenterDistal(1:3);
%--left lower limb
dim.GHUL=Skeleton.Pelvis.JointCenterDistal2(1:3);
dim.GKNL=Skeleton.Thigh_L.JointCenterDistal(1:3);
dim.GSPL=Skeleton.Leg_L.JointCenterDistal(1:3);
%--spine
dim.GLK=Skeleton.Pelvis.JointCenterDistal3(1:3);
dim.GBL=Skeleton.Spine1.JointCenterDistal(1:3);
dim.GHB=Skeleton.Spine2.JointCenterDistal(1:3);
dim.GKH=Skeleton.Spine3.JointCenterDistal(1:3);
%--right upper limb
dim.GSBR=Skeleton.Spine2.JointCenterDistal2(1:3);
dim.GSR=Skeleton.Clavicle_R.JointCenterDistal(1:3);
dim.GELR=Skeleton.Arm_R.JointCenterDistal(1:3);
dim.GHAR=Skeleton.Forearm_R.JointCenterDistal(1:3);
%--left upper limb
dim.GSBL=Skeleton.Spine2.JointCenterDistal3(1:3);
dim.GSL=Skeleton.Clavicle_L.JointCenterDistal(1:3);
dim.GELL=Skeleton.Arm_L.JointCenterDistal(1:3);
dim.GHAL=Skeleton.Forearm_L.JointCenterDistal(1:3);

file=[RepRPx Subject '\' Subject '.ramsisDimensions.mat'];
save(file,'dim');

%--read a posture 
file=[RepModel 'piper_zero.rmr'];
angrmr=loadrmr(file);

r2d=180/pi;
%--calculate the scan posture 
%--right lower limb
CurrentListOfSegments={'Pelvis','Thigh_R','Leg_R'}; 
angrmr=UpdatePosture(CurrentListOfSegments,angrmr,Skeleton,Q0);
%--left lower limb
CurrentListOfSegments={'Pelvis','Thigh_L','Leg_L'};
angrmr=UpdatePosture(CurrentListOfSegments,angrmr,Skeleton,Q0);
%--spine 
CurrentListOfSegments={'Pelvis','Spine1','Spine2','Spine3'};
angrmr=UpdatePosture(CurrentListOfSegments,angrmr,Skeleton,Q0);
%--right upper limb
Q0=Skeleton.Spine2.Toisb(1:3,1:3);
CurrentListOfSegments={'Clavicle_R','Arm_R','Forearm_R'};
angrmr=UpdatePosture(CurrentListOfSegments,angrmr,Skeleton,Q0);
%--left upper limb
CurrentListOfSegments={'Clavicle_L','Arm_L','Forearm_L'};
angrmr=UpdatePosture(CurrentListOfSegments,angrmr,Skeleton,Q0);

% %--spine + right upper limb
% CurrentListOfSegments={'Pelvis','Spine1','Spine2','Clavicle_R','Arm_R','Forearm_R'};
% angrmr=UpdatePosture(CurrentListOfSegments,angrmr,Skeleton,Q0);
% %--spine + left upper limb
% CurrentListOfSegments={'Pelvis','Spine1','Spine2','Clavicle_L','Arm_L','Forearm_L'};
% angrmr=UpdatePosture(CurrentListOfSegments,angrmr,Skeleton,Q0);

% Q=Skeleton.Pelvis.Toisb(1:3,1:3); t=Skeleton.Pelvis.Toisb(1:3,4);
% angrmr.GHZ.x=t(1);angrmr.GHZ.y=t(2);angrmr.GHZ.z=t(3);
% R=Q0'*Q;ang=rotro2eu('YXZ',R)*r2d;
% angrmr.GHZ.rx=ang(2);angrmr.GHZ.ry=ang(1);angrmr.GHZ.rz=ang(3);
% %--GHUR
% Q0=Q;
% Q=Skeleton.Thigh_R.Toisb(1:3,1:3); 
% R=Q0'*Q;ang=rotro2eu('YXZ',R)*r2d;
% angrmr.GHUR.rx=ang(2);angrmr.GHUR.ry=ang(1);angrmr.GHUR.rz=ang(3);
% %--GKNR
% Q0=Q;
% Q=Skeleton.Leg_R.Toisb(1:3,1:3); 
% R=Q0'*Q;ang=rotro2eu('YXZ',R)*r2d;
% angrmr.GKNR.rx=ang(2);angrmr.GKNR.ry=ang(1);angrmr.GKNR.rz=ang(3);

%--save scan posture
file=[RepRPx Subject '\' Subject '.ScanPosture.rmr'];
savermr(angrmr,file);

%--read a posture 
file=[RepRPx Subject '\' 'CCTs635.L5S1Flexion30.rmr'];
angrmr=loadrmr(file);

%--calculate 4*4 passage matrice for the present model, which is used to
%put all local coordinates of skeleton into global coordinate system
ToG=reconst_mvt(model,dim,angrmr);




%--new position of all segments in the global coordinate system and
%visualize
CurrentListOfSegments=fieldnames(Skeleton);
for iSeg=1:length(CurrentListOfSegments)
    SegName=CurrentListOfSegments{iSeg};
    JointName=Skeleton.(SegName).RamsisPointProximal;
    To=ToG.(JointName);Q=To(1:3,1:3);t=To(1:3,4);
    mesh=Skeleton.(SegName).Patch;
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
