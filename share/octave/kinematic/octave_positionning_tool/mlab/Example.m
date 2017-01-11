function Example

%%%%%%%%%%%%%%
%%%%%%
% Load a pevis and femur in stl and then visualize them 
% Defir the body coordinate systems (BCS) of the pelvis and femur 
% Calculate the angles along the hip joint coordinate system JCS 
%%%%%%
%%%%%%%%%%%%%%


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% Load the repertories with required functions
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
Racine='D:\wang\Documents\boulot\contrats\Piper\';
RepMlab=[Racine 'WPs\WP2\mlab\'];
RepStl=[Racine 'Data\Templates\'];

%--add path
addpath([RepMlab 'loadsave\']); 
% addpath([RepMlab 'script\']); 
% addpath([RepMlab 'Input\']); 
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% Load the template data and visualize 
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%


file=[RepStl 'CCTs635_BP151_Hip_R.bin.stl']; %right pevis
[v, f, n, c, stltitle] = stlread(file);
figure(1); clf; axis off;axis equal;
hpelvis=patch('Faces',f,'Vertices',v); axis equal;
set(hpelvis,'facecolor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud');

file=[RepStl 'CCTs635_BP153_Femur_R.bin.stl']; %right femur
[v, f, n, c, stltitle] = stlread(file);
hold on;
hfemur=patch('Faces',f,'Vertices',v);
set(hfemur,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 

file=[RepStl 'CCTs635_BP152_Hip_L.bin.stl']; %left pevis
[v, f, n, c, stltitle] = stlread(file);
hold on;
lpelvis=patch('Faces',f,'Vertices',v);
set(lpelvis,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 

file=[RepStl 'CCTs635_BP154_Femur_L.bin.stl']; %left femur
[v, f, n, c, stltitle] = stlread(file);
hold on;
lfemur=patch('Faces',f,'Vertices',v);
set(lfemur,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 

file=[RepStl 'CCTs635_BP157_Tibia_R.bin.stl']; %right tibia
[v, f, n, c, stltitle] = stlread(file);
hold on;
rtibia=patch('Faces',f,'Vertices',v);
set(rtibia,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 

file=[RepStl 'CCTs635_BP158_Tibia_L.bin.stl']; %left tibia
[v, f, n, c, stltitle] = stlread(file);
hold on;
ltibia=patch('Faces',f,'Vertices',v);
set(ltibia,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 

file=[RepStl 'CCTs635_BP159_Fibula_R.bin.stl']; %right fibula
[v, f, n, c, stltitle] = stlread(file);
hold on;
rfibula=patch('Faces',f,'Vertices',v);
set(rfibula,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 

file=[RepStl 'CCTs635_BP160_Fibula_L.bin.stl']; %left fibula
[v, f, n, c, stltitle] = stlread(file);
hold on;
lfibula=patch('Faces',f,'Vertices',v);
set(lfibula,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 

file=[RepStl 'CCTs635_BP243_Foot_R.bin.stl']; %right foot
[v, f, n, c, stltitle] = stlread(file);
hold on;
rfoot=patch('Faces',f,'Vertices',v);
set(rfoot,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 

file=[RepStl 'CCTs635_BP244_Foot_L.bin.stl']; %left foot
[v, f, n, c, stltitle] = stlread(file);
hold on;
lfoot=patch('Faces',f,'Vertices',v);
set(lfoot,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 





file=[RepStl 'CCTs635_BP255_Sacrum.bin.stl']; %sacrum
[v, f, n, c, stltitle] = stlread(file);
hold on;
Sacrum=patch('Faces',f,'Vertices',v);
set(Sacrum,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 

file=[RepStl 'CCTs635_BP049_Lumbar_L1.bin.stl']; %lumbar
[v, f, n, c, stltitle] = stlread(file);
hold on;
L1=patch('Faces',f,'Vertices',v);
set(L1,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 

file=[RepStl 'CCTs635_BP050_Lumbar_L2.bin.stl']; %lumbar
[v, f, n, c, stltitle] = stlread(file);
hold on;
L2=patch('Faces',f,'Vertices',v);
set(L2,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 

file=[RepStl 'CCTs635_BP051_Lumbar_L3.bin.stl']; %lumbar
[v, f, n, c, stltitle] = stlread(file);
hold on;
L3=patch('Faces',f,'Vertices',v);
set(L3,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 

file=[RepStl 'CCTs635_BP052_Lumbar_L4.bin.stl']; %lumbar
[v, f, n, c, stltitle] = stlread(file);
hold on;
L4=patch('Faces',f,'Vertices',v);
set(L4,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 

file=[RepStl 'CCTs635_BP053_Lumbar_L5.bin.stl']; %lumbar
[v, f, n, c, stltitle] = stlread(file);
hold on;
L5=patch('Faces',f,'Vertices',v);
set(L5,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 

file=[RepStl 'CCTs635_BP037_Thoracic_T01.bin.stl']; %thoracic
[v, f, n, c, stltitle] = stlread(file);
hold on;
T1=patch('Faces',f,'Vertices',v);
set(T1,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 

file=[RepStl 'CCTs635_BP038_Thoracic_T02.bin.stl']; %thoracic
[v, f, n, c, stltitle] = stlread(file);
hold on;
T2=patch('Faces',f,'Vertices',v);
set(T2,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 

file=[RepStl 'CCTs635_BP039_Thoracic_T03.bin.stl']; %thoracic
[v, f, n, c, stltitle] = stlread(file);
hold on;
T3=patch('Faces',f,'Vertices',v);
set(T3,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 

file=[RepStl 'CCTs635_BP040_Thoracic_T04.bin.stl']; %thoracic
[v, f, n, c, stltitle] = stlread(file);
hold on;
T4=patch('Faces',f,'Vertices',v);
set(T4,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 

file=[RepStl 'CCTs635_BP041_Thoracic_T05.bin.stl']; %thoracic
[v, f, n, c, stltitle] = stlread(file);
hold on;
T5=patch('Faces',f,'Vertices',v);
set(T5,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 

file=[RepStl 'CCTs635_BP042_Thoracic_T06.bin.stl']; %thoracic
[v, f, n, c, stltitle] = stlread(file);
hold on;
T6=patch('Faces',f,'Vertices',v);
set(T6,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 

file=[RepStl 'CCTs635_BP043_Thoracic_T07.bin.stl']; %thoracic
[v, f, n, c, stltitle] = stlread(file);
hold on;
T7=patch('Faces',f,'Vertices',v);
set(T7,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 

file=[RepStl 'CCTs635_BP044_Thoracic_T08.bin.stl']; %thoracic
[v, f, n, c, stltitle] = stlread(file);
hold on;
T8=patch('Faces',f,'Vertices',v);
set(T8,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 

file=[RepStl 'CCTs635_BP045_Thoracic_T09.bin.stl']; %thoracic
[v, f, n, c, stltitle] = stlread(file);
hold on;
T9=patch('Faces',f,'Vertices',v);
set(T9,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 

file=[RepStl 'CCTs635_BP046_Thoracic_T10.bin.stl']; %thoracic
[v, f, n, c, stltitle] = stlread(file);
hold on;
T10=patch('Faces',f,'Vertices',v);
set(T10,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 

file=[RepStl 'CCTs635_BP047_Thoracic_T11.bin.stl']; %thoracic
[v, f, n, c, stltitle] = stlread(file);
hold on;
T11=patch('Faces',f,'Vertices',v);
set(T11,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 

file=[RepStl 'CCTs635_BP048_Thoracic_T12.bin.stl']; %thoracic
[v, f, n, c, stltitle] = stlread(file);
hold on;
T12=patch('Faces',f,'Vertices',v);
set(T12,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 

file=[RepStl 'CCTs635_BP030_Cervical_C1.bin.stl']; %Cervical
[v, f, n, c, stltitle] = stlread(file);
hold on;
C1=patch('Faces',f,'Vertices',v);
set(C1,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 

file=[RepStl 'CCTs635_BP031_Cervical_C2.bin.stl']; %cervical
[v, f, n, c, stltitle] = stlread(file);
hold on;
C2=patch('Faces',f,'Vertices',v);
set(C2,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 

file=[RepStl 'CCTs635_BP032_Cervical_C3.bin.stl']; %cervical
[v, f, n, c, stltitle] = stlread(file);
hold on;
C3=patch('Faces',f,'Vertices',v);
set(C3,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 

file=[RepStl 'CCTs635_BP033_Cervical_C4.bin.stl']; %cervical
[v, f, n, c, stltitle] = stlread(file);
hold on;
C4=patch('Faces',f,'Vertices',v);
set(C4,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 

file=[RepStl 'CCTs635_BP034_Cervical_C5.bin.stl']; %cervical
[v, f, n, c, stltitle] = stlread(file);
hold on;
C5=patch('Faces',f,'Vertices',v);
set(C5,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 

file=[RepStl 'CCTs635_BP035_Cervical_C6.bin.stl']; %cervical
[v, f, n, c, stltitle] = stlread(file);
hold on;
C6=patch('Faces',f,'Vertices',v);
set(C6,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 

file=[RepStl 'CCTs635_BP036_Cervical_C7.bin.stl']; %cervical
[v, f, n, c, stltitle] = stlread(file);
hold on;
C7=patch('Faces',f,'Vertices',v);
set(C7,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 

% file=[RepStl 'CCTs635_BP251_Skull.bin.stl']; %skull
% [v, f, n, c, stltitle] = stlread(file);
% hold on;
% skull=patch('Faces',f,'Vertices',v);
% set(skull,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 
% 
% file=[RepStl 'CCTs635_BP020_Mandible.bin.stl']; %mandible
% [v, f, n, c, stltitle] = stlread(file);
% hold on;
% mandible=patch('Faces',f,'Vertices',v);
% set(mandible,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 


file=[RepStl 'CCTs635_BP087_Clavicle_R.bin.stl']; %right clavicle
[v, f, n, c, stltitle] = stlread(file);
hold on;
rclavicle=patch('Faces',f,'Vertices',v);
set(rclavicle,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 

file=[RepStl 'CCTs635_BP088_Clavicle_L.bin.stl']; %left clavicle
[v, f, n, c, stltitle] = stlread(file);
hold on;
lclavicle=patch('Faces',f,'Vertices',v);
set(lclavicle,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 

file=[RepStl 'CCTs635_BP091_Humerus_R.bin.stl']; %right humerus
[v, f, n, c, stltitle] = stlread(file);
hold on;
rhumerus=patch('Faces',f,'Vertices',v);
set(rhumerus,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 

file=[RepStl 'CCTs635_BP092_Humerus_L.bin.stl']; %left humerus
[v, f, n, c, stltitle] = stlread(file);
hold on;
lhumerus=patch('Faces',f,'Vertices',v);
set(lhumerus,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 

file=[RepStl 'CCTs635_BP089_Scapula_R.bin.stl']; %right scapula
[v, f, n, c, stltitle] = stlread(file);
hold on;
rscapula=patch('Faces',f,'Vertices',v);
set(rscapula,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 

file=[RepStl 'CCTs635_BP090_Scapula_L.bin.stl']; %left scapula
[v, f, n, c, stltitle] = stlread(file);
hold on;
lscapula=patch('Faces',f,'Vertices',v);
set(lscapula,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 


file=[RepStl 'CCTs635_BP093_Ulna_R.bin.stl']; %right ulna
[v, f, n, c, stltitle] = stlread(file);
hold on;
rulna=patch('Faces',f,'Vertices',v);
set(rulna,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 

file=[RepStl 'CCTs635_BP094_Ulna_L.bin.stl']; %left ulna
[v, f, n, c, stltitle] = stlread(file);
hold on;
lulna=patch('Faces',f,'Vertices',v);
set(lulna,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 

file=[RepStl 'CCTs635_BP095_Radius_R.bin.stl']; %right radius
[v, f, n, c, stltitle] = stlread(file);
hold on;
rradius=patch('Faces',f,'Vertices',v);
set(rradius,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 

file=[RepStl 'CCTs635_BP096_Radius_L.bin.stl']; %left radius
[v, f, n, c, stltitle] = stlread(file);
hold on;
lradius=patch('Faces',f,'Vertices',v);
set(lradius,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 

file=[RepStl 'CCTs635_BP241_Hand_R.bin.stl']; %right hand
[v, f, n, c, stltitle] = stlread(file);
hold on;
rhand=patch('Faces',f,'Vertices',v);
set(rhand,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 

file=[RepStl 'CCTs635_BP242_Hand_L.bin.stl']; %left hand
[v, f, n, c, stltitle] = stlread(file);
hold on;
lhand=patch('Faces',f,'Vertices',v);
set(lhand,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 

% file=[RepStl 'CCTs635_BP071_thorax.bin.stl']; %thorax
% [v, f, n, c, stltitle] = stlread(file);
% hold on;
% thorax=patch('Faces',f,'Vertices',v);
% set(thorax,'FaceColor',[0.7 0.7 0.7],'EdgeColor','none','facelighting','Gouraud'); 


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
