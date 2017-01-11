function main

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%%%%%%
% Load the skeketon in a global coordinate system 
% Visualize the skeleton
% Define the body coordinate systems (BCS) of each body segment accoording
% to ISB
% Calculate the angles along the joint coordinate system according to ISB
% Export each body mesh in its local ccordinate system
% Export the ISB joint angles
%%%%%%
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%


%-- define path
Racine='D:\wang\Documents\boulot\contrats\Piper\';
RepMlab=[Racine 'WPs\WP2\mlab\'];
RepStl=[Racine 'Data\Templates\'];

%--add path
addpath([RepMlab 'loadsave\']); 
% addpath([RepMlab 'script\']); 
% addpath([RepMlab 'Input\']); 

BodySegmentNames={'Femur_R','Sacrum','Femur_L',... %pelvis
    'Hip_R','Tibia_R','Fibula_R','Foot_R',... % right lower limb
    'Hip_L','Tibia_L','Fibula_L','Foot_L',... % left lower limb
    'Lumbar_L1','Lumbar_L2','Lumbar_L3','Lumbar_L4','Lumbar_L5',... %lumbar vertebrae
    'Thoracic_T01','Thoracic_T02','Thoracic_T03','Thoracic_T04','Thoracic_T05','Thoracic_T06',... % thoracic vertebrae
    'Thoracic_T07','Thoracic_T08','Thoracic_T09','Thoracic_T10','Thoracic_T11','Thoracic_T12',...
    'Cervical_C1','Cervical_C2','Cervical_C3','Cervical_C4','Cervical_C5','Cervical_C6','Cervical_C7'... %cervical
    'Skull',... 
    'Clavicle_R','Scapula_R','Humerus_R','Ulna_R','Radius_R','Hand_R',... %right upper limb
    'Clavicle_L','Scapula_L','Humerus_L','Ulna_L','Radius_L','Hand_L',... %right upper limb
    };

BodySegmentNumbers={'BP153','BP255','BP154',... %pelvis
    'BP151','BP157','BP159','BP243',... % right lower limb
    'BP152','BP158','BP160','BP244',... % left lower limb
    'BP049','BP050','BP051','BP052','BP053',... %lumbar vertebrae
    'BP037','BP038','BP039','BP040','BP041','BP042',... % thoracic vertebrae
    'BP043','BP044','BP045','BP046','BP047','BP048',...
    'BP030','BP031','BP032','BP033','BP034','BP035','BP036'... %cervical
    'BP251',... 
    'BP087','BP089','BP091','BP093','BP095','BP241',... %right upper limb
    'BP088','BP090','BP092','BP094','BP096','BP242',... %right upper limb
    };

LandmarkNames={'ASIS_R','ASIS_L','

%--subject to be visualized
Subject='CCTs635'; ext='.bin.stl';

figure(1); clf; axis off;axis equal;
for iSeg=1:length(BodySegmentNames)
    file=[RepStl Subject '_' BodySegmentNumbers{iSeg} '_' BodySegmentNames{iSeg} ext]; disp(BodySegmentNames{iSeg});
    [v, f, n, c, stltitle] = stlread(file);
    hseg=patch('Faces',f,'Vertices',v);
    set(hseg,'facecolor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud');
end

hlight1=light('position',[0 0 -500]);
hlight2=light('position',[0 -500 0]);
hlight3=light('position',[0 0 500]);
%hlight4=light('position',[0 500 0]);


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%define BCS of the pelvis and femur
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% file=[RepStl, 'CCTs635_listOfLandmarksSkeleton.csv'];
% TabALnames=loadTabCsv(file);
% ListALNames={TabALnames.Code};
% file=[RepStl, 'CCTs635_LandmarksSkeleton.csv'];
% TabALData=loadTabCsv(file);

file=[RepStl, 'CCTs635_PositioningLandmarks.csv'];
TabALnames=loadTabCsv(file);
ListALNames={TabALnames.NAME};



k=0;
% %extraction of ALs of the pelvis
NameAL='ASIS_R';id=find(strcmp(ListALNames,NameAL));
RIAS=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=RIAS;
NameAL='ASIS_L';id=find(strcmp(ListALNames,NameAL));
LIAS=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=LIAS;
NameAL='PSIS_R';id=find(strcmp(ListALNames,NameAL));
RIPS=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=RIPS;
NameAL='PSIS_L';id=find(strcmp(ListALNames,NameAL));
LIPS=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=LIPS;
% 
% 
% % 
% %extraction of ALs of the femur
NameAL='FEL_L'; id=find(strcmp(ListALNames,NameAL));
FELL=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1; TabLM(k).Name=NameAL; TabLM(k).Data=FELL;
NameAL='FEL_R';id=find(strcmp(ListALNames,NameAL));
FELR=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=FELR;
NameAL='FEM_L';id=find(strcmp(ListALNames,NameAL));
FEML=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=FEML;
NameAL='FEM_R';id=find(strcmp(ListALNames,NameAL));
FEMR=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=FEMR;

%extraction of ALs of the right tibia
NameAL='MM_R';id=find(strcmp(ListALNames,NameAL));
MMR=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=MMR;
NameAL='LM_R';id=find(strcmp(ListALNames,NameAL));
LMR=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=LMR;
NameAL='MC_R';id=find(strcmp(ListALNames,NameAL));
MCR=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=MCR;
NameAL='LC_R';id=find(strcmp(ListALNames,NameAL));
LCR=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=LCR;

%extraction of ALs of the left tibia
NameAL='MM_L';id=find(strcmp(ListALNames,NameAL));
MML=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=MML;
NameAL='LM_L';id=find(strcmp(ListALNames,NameAL));
LML=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=LML;
NameAL='MC_L';id=find(strcmp(ListALNames,NameAL));
MCL=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=MCL;
NameAL='LC_L';id=find(strcmp(ListALNames,NameAL));
LCL=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=LCL;


%extraction of ALs of the right scapula
NameAL='AA_R';id=find(strcmp(ListALNames,NameAL));
AAR=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=AAR;
NameAL='TS_R';id=find(strcmp(ListALNames,NameAL));
TSR=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=TSR;
NameAL='AI_R';id=find(strcmp(ListALNames,NameAL));
AIR=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=AIR;

%extraction of ALs of the left scapula
NameAL='AA_L';id=find(strcmp(ListALNames,NameAL));
AAL=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=AAL;
NameAL='TS_L';id=find(strcmp(ListALNames,NameAL));
TSL=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=TSL;
NameAL='AI_L';id=find(strcmp(ListALNames,NameAL));
AIL=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=AIL;

%extraction of ALs of the right humerus
NameAL='EL_R';id=find(strcmp(ListALNames,NameAL));
ELR=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=ELR;
NameAL='EM_R';id=find(strcmp(ListALNames,NameAL));
EMR=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=EMR;

%extraction of ALs of the left humerus
NameAL='EL_L';id=find(strcmp(ListALNames,NameAL));
ELL=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=ELL;
NameAL='EM_L';id=find(strcmp(ListALNames,NameAL));
EML=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=EML;


%extraction of ALs of the right radius 
NameAL='RS_R';id=find(strcmp(ListALNames,NameAL));
RSR=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=RSR;
NameAL='US_R';id=find(strcmp(ListALNames,NameAL));
USR=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=USR;
NameAL='EL_R';id=find(strcmp(ListALNames,NameAL));
ELR=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=ELR;


%extraction of ALs of the left radius 
NameAL='RS_L';id=find(strcmp(ListALNames,NameAL));
RSL=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=RSL;
NameAL='US_L';id=find(strcmp(ListALNames,NameAL));
USL=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=USL;
NameAL='EL_L';id=find(strcmp(ListALNames,NameAL));
ELL=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=ELL;


%extraction of ALs of the right clavicle
NameAL='AC_R';id=find(strcmp(ListALNames,NameAL));
ACR=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=ACR;
NameAL='SC_R';id=find(strcmp(ListALNames,NameAL));
SCR=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=SCR;
NameAL='VT08';id=find(strcmp(ListALNames,NameAL));
T8=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=T8;
NameAL='VC7';id=find(strcmp(ListALNames,NameAL));
C7=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=C7;


%extraction of ALs of the left clavicle
NameAL='AC_L';id=find(strcmp(ListALNames,NameAL));
ACL=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=ACL;
NameAL='SC_L';id=find(strcmp(ListALNames,NameAL));
SCL=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=SCL;


%extraction of ALs of the spine
NameAL='VL1';id=find(strcmp(ListALNames,NameAL));
VL1=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VL1;
NameAL='DL1';id=find(strcmp(ListALNames,NameAL));
DL1=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DL1;
NameAL='VC1';id=find(strcmp(ListALNames,NameAL));
VC1=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VC1;
NameAL='VL5';id=find(strcmp(ListALNames,NameAL));
VL5=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VL5;

NameAL='VL5';id=find(strcmp(ListALNames,NameAL));
VL5=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VL5;
NameAL='DL5';id=find(strcmp(ListALNames,NameAL));
DL5=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DL5;


NameAL='VT01';id=find(strcmp(ListALNames,NameAL));
VT01=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VT01;
NameAL='DT01';id=find(strcmp(ListALNames,NameAL));
DT01=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DT01;

NameAL='VT12';id=find(strcmp(ListALNames,NameAL));
VT12=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VT12;
NameAL='DT12';id=find(strcmp(ListALNames,NameAL));
DT12=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DT12;


NameAL='VC1';id=find(strcmp(ListALNames,NameAL));
VC1=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VC1;
NameAL='DC1';id=find(strcmp(ListALNames,NameAL));
DC1=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DC1;

NameAL='VC7';id=find(strcmp(ListALNames,NameAL));
VC7=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VC7;
NameAL='DC7';id=find(strcmp(ListALNames,NameAL));
DC7=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DC7;

%--visualize the LMs
Visualize_LM(5,TabLM);


%vertebral

%BCS of pelvis
[O_pelvis,Q_pelvis]=BCS_pelvis(RIAS,LIAS,RIPS,LIPS);
visu_axe(Q_pelvis,O_pelvis,200,'r');

%BCS of the right femur
[O_femur_R,Q_femur_R]=BCS_femur_R(FEMR,FELR,'rotule_femur_R.stl','rotule_pelvis_R.stl');
%tra_xyz(Q_femur_R,O_femur_R,1,'red')
visu_axe(Q_femur_R,O_femur_R,200,'r');

%BCS of the left femur
[O_femur_L,Q_femur_L]=BCS_femur_L(FEML,FELL,'rotule_femur_L.stl','rotule_pelvis_L.stl');
visu_axe(Q_femur_L,O_femur_L,200,'r');

%BCS of the right tibia
[O_tibia_R,Q_tibia_R]=BCS_tibia_R(MMR,LMR,MCR,LCR);
visu_axe(Q_tibia_R,O_tibia_R,200,'r');


%BCS of the left tibia
[O_tibia_L,Q_tibia_L]=BCS_tibia_L(MML,LML,MCL,LCL);
visu_axe(Q_tibia_L,O_tibia_L,200,'r');
%fibula

%right foot
[O_foot_R,Q_foot_R]=BCS_foot_R(MMR,LMR,MCR,LCR);
visu_axe(Q_foot_R,O_foot_R,200,'r');
% 
% %left foot
[O_foot_L,Q_foot_L]=BCS_foot_L(MML,LML,MCL,LCL);
visu_axe(Q_foot_L,O_foot_L,200,'r');


%BCS of the spine
[O_spine_L1,Q_spine_L1]=BCS_Spine('Body_Lumbar_L1',VL1,DL1,VC1,VL5,'endplate_up_L1.stl','endplate_down_L1.stl');
visu_axe(Q_spine_L1,O_spine_L1,200,'r');

[O_spine_L5,Q_spine_L5]=BCS_Spine('Body_Lumbar_L5',VL5,DL5,VC1,VL5,'endplate_up_L5.stl','endplate_down_L5.stl');
visu_axe(Q_spine_L5,O_spine_L5,200,'r');

[O_spine_T01,Q_spine_T01]=BCS_Spine('Body_Thoracic_T01',VT01,DT01,VC1,VL5,'endplate_up_T01.stl','endplate_down_T01.stl');
visu_axe(Q_spine_T01,O_spine_T01,200,'r');

[O_spine_T12,Q_spine_T12]=BCS_Spine('Body_Thoracic_T12',VT12,DT12,VC1,VL5,'endplate_up_T12.stl','endplate_down_T12.stl');
visu_axe(Q_spine_T12,O_spine_T12,200,'r');

[O_spine_C1,Q_spine_C1]=BCS_Spine('Body_Cervical_C1',VC1,DC1,VC1,VL5,'','endplate_down_C1.stl');
visu_axe(Q_spine_C1,O_spine_C1,200,'r');

[O_spine_C7,Q_spine_C7]=BCS_Spine('Body_Cervical_C7',VC7,DC7,VC1,VL5,'endplate_up_C7.stl','endplate_down_C7.stl');
visu_axe(Q_spine_C7,O_spine_C7,200,'r');

% %BCS of the right clavicle
% [O_clavicle_R,Q_clavicle_R]=BCS_Clavicle_R(ACR,SCR,C7,T8);
% visu_axe(Q_clavicle_R,O_clavicle_R,200,'r');
% 
% %BCS of the left clavicle
% [O_clavicle_L,Q_clavicle_L]=BCS_Clavicle_L(ACL,SCL,C7,T8);
% visu_axe(Q_clavicle_L,O_clavicle_L,200,'r');

%BCS of the right scapula
[O_scapula_R,Q_scapula_R]=BCS_Scapula_R(AAR,TSR,AIR);
visu_axe(Q_scapula_R,O_scapula_R,200,'r');

%BCS of the left scapula
[O_scapula_L,Q_scapula_L]=BCS_Scapula_L(AAL,TSL,AIL);
visu_axe(Q_scapula_L,O_scapula_L,200,'r');

%BCS of the right humerus
[O_humerus_R,Q_humerus_R]=BCS_Humerus_R(ELR,EMR,'rotule_humerus_R.stl');
visu_axe(Q_humerus_R,O_humerus_R,200,'r');

%BCS of the left humerus
[O_humerus_L,Q_humerus_L]=BCS_Humerus_L(ELL,EML,'rotule_humerus_L.stl');
visu_axe(Q_humerus_L,O_humerus_L,200,'r');
%ulna

%BCS of the right radius
[O_radius_R,Q_radius_R]=BCS_Radius_R(RSR,USR,ELR);
visu_axe(Q_radius_R,O_radius_R,200,'r');

%BCS of the left radius
[O_radius_L,Q_radius_L]=BCS_Radius_L(RSL,USL,ELL);
visu_axe(Q_radius_L,O_radius_L,200,'r');
%hand

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%Calculate the angles along hip JCS
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%R=Q_pelvis'*Q_femur_R;
%[psi,teta,phi]=weuler_zyx(R,[0 0 0]);
%psi*180/pi
%teta*180/pi
%phi*180/pi

%psi
%teta
%phi

% besoin toolbox robotics
%eulzyx=rotm2eul(R,'ZYX') 


%hip joint right
j=0;

R=Q_pelvis'*Q_femur_R;
%R
eulYXZ=rotro2eu('YXZ',R);
%eulYXZ
j=j+1;
joint(j).name='GHUR';
joint(j).angles=[eulYXZ(3) eulYXZ(2) eulYXZ(1)] ;
% joint(1).name
% joint(1).angles

%hip joint left
R=Q_pelvis'*Q_femur_L;
eulYXZ=rotro2eu('YXZ',R);
j=j+1;
joint(j).name='GHUL';
joint(j).angles=[eulYXZ(3) eulYXZ(2) eulYXZ(1)] ;

%knee right
R=Q_femur_R'*Q_tibia_R;
eulYXZ=rotro2eu('YXZ',R);
j=j+1;
joint(j).name='GKNR';
joint(j).angles=[eulYXZ(3) eulYXZ(2) eulYXZ(1)] ;

%knee left
R=Q_femur_L'*Q_tibia_L;
eulYXZ=rotro2eu('YXZ',R);
j=j+1;
joint(j).name='GKNL';
joint(j).angles=[eulYXZ(3) eulYXZ(2) eulYXZ(1)] ;

%ankle right joint
R=Q_tibia_R'*Q_foot_R;
eulYXZ=rotro2eu('YXZ',R);
j=j+1;
joint(j).name='GSPR';
joint(j).angles=[eulYXZ(3) eulYXZ(2) eulYXZ(1)] ;

%ankle left joint
R=Q_tibia_L'*Q_foot_L;
eulYXZ=rotro2eu('YXZ',R);
j=j+1;
joint(j).name='GSPL';
joint(j).angles=[eulYXZ(3) eulYXZ(2) eulYXZ(1)] ;


%shoulder joint right
R=Q_scapula_R'*Q_humerus_R;
eulYXZ=rotro2eu('YXZ',R);
j=j+1;
joint(j).name='GSR';
joint(j).angles=[eulYXZ(3) eulYXZ(2) eulYXZ(1)] ;

%shoulder joint left
R=Q_scapula_L'*Q_humerus_L;
eulYXZ=rotro2eu('YXZ',R);
j=j+1;
joint(j).name='GSL';
joint(j).angles=[eulYXZ(3) eulYXZ(2) eulYXZ(1)] ;

%elbow right
R=Q_humerus_R'*Q_radius_R;
eulYXZ=rotro2eu('YXZ',R);
j=j+1;
joint(j).name='GELR';
joint(j).angles=[eulYXZ(3) eulYXZ(2) eulYXZ(1)] ;

%elbow left
R=Q_humerus_L'*Q_radius_L;
eulYXZ=rotro2eu('YXZ',R);
j=j+1;
joint(j).name='GELL';
joint(j).angles=[eulYXZ(3) eulYXZ(2) eulYXZ(1)] ;

%
R=Q_pelvis'*Q_spine_L5;
eulYXZ=rotro2eu('YXZ',R);
j=j+1;
joint(j).name='GLK';
joint(j).angles=[eulYXZ(3) eulYXZ(2) eulYXZ(1)] ;

R=Q_spine_L5'*Q_spine_L1;
eulYXZ=rotro2eu('YXZ',R);
j=j+1;
joint(j).name='GLL';
joint(j).angles=[eulYXZ(3) eulYXZ(2) eulYXZ(1)] ;

R=Q_spine_L1'*Q_spine_T12;
eulYXZ=rotro2eu('YXZ',R);
j=j+1;
joint(j).name='GBL';
joint(j).angles=[eulYXZ(3) eulYXZ(2) eulYXZ(1)] ;

R=Q_spine_T12'*Q_spine_T01;
eulYXZ=rotro2eu('YXZ',R);
j=j+1;
joint(j).name='GBB';
joint(j).angles=[eulYXZ(3) eulYXZ(2) eulYXZ(1)] ;

R=Q_spine_T01'*Q_spine_C7;
eulYXZ=rotro2eu('YXZ',R);
j=j+1;
joint(j).name='GHB';
joint(j).angles=[eulYXZ(3) eulYXZ(2) eulYXZ(1)] ;

R=Q_spine_C7'*Q_spine_C1;
eulYXZ=rotro2eu('YXZ',R);
j=j+1;
joint(j).name='GHH';
joint(j).angles=[eulYXZ(3) eulYXZ(2) eulYXZ(1)] ;

joint(1).name
joint(1).angles*180/pi
joint(1).angles


joint(3).name
joint(3).angles*180/pi

joint(5).name
joint(5).angles*180/pi


end
