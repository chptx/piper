function CreateBodyStructureXmlFiles

%CreateBodyStructureXmlFiles create Body Structure xml files

%-- define path
%Racine='C:\Users\wang.PBRO-14-031\Documents\MATLAB\Guillaume\';
Racine='D:\pacquaut\Documents\octave_positionning_tool\';
RepMlab=[Racine 'mlab\'];
RepStl=[Racine 'Data\Templates\Scan\'];
RepModel=[RepMlab 'kinematic\']
RepRPx=[Racine 'Data\RPx\'];

%--add path
addpath([RepMlab 'loadsave\']); 
addpath([RepMlab 'model.kinematic\']); 

%--subject to be visualized
Subject='CCTs635'; ext='.bin.stl';

%--to generate body structure xml

% % pelvis
% Body.Pelvis.Bones={'Hip_R','Sacrum','Hip_L'};Body.Pelvis.Codes={'BP151','BP255','BP152'};
% Body.Pelvis.BodyName='pelvis';
% % right lower limb
% Body.Thigh_R.Bones={'Femur_R'};Body.Thigh_R.Codes={'BP153'};Body.Thigh_R.BodyName='right thigh';
% Body.Leg_R.Bones={'Tibia_R','Fibula_R'};Body.Leg_R.Codes={'BP157','BP159'};Body.Leg_R.BodyName='right lower leg';
% Body.Foot_R.Bones={'Foot_R'};Body.Foot_R.Codes={'BP243'};Body.Foot_R.BodyName='right foot';
% % left lower limb
% Body.Thigh_L.Bones={'Femur_L'};Body.Thigh_L.Codes={'BP154'};Body.Thigh_L.BodyName='left thigh';
% Body.Leg_L.Bones={'Tibia_L','Fibula_L'};Body.Leg_L.Codes={'BP158','BP160'};Body.Leg_L.BodyName='left lower leg';
% Body.Foot_L.Bones={'Foot_L'};Body.Foot_L.Codes={'BP244'};Body.Foot_L.BodyName='left foot';
% % skull
% Body.Skull.Bones={'Skull'};Body.Skull.Codes={'BP251'};Body.Skull.BodyName='head'; 
% % spine 3: cervical 1 ? cervical 4
% Body.Spine3.Bones={'Cervical_C1','Cervical_C2','Cervical_C3','Cervical_C4',...
%                    'Cervical_C5','Cervical_C6','Cervical_C7'};
% Body.Spine3.Codes={'BP030','BP031','BP032','BP033',...
%                    'BP034','BP035','BP036'};
% Body.Spine3.BodyName='upper thoracic spine';
% % spine 2: thoracique 1 ? thoracique 12
% Body.Spine2.Bones={'Thoracic_T01','Thoracic_T02','Thoracic_T03','Thoracic_T04',...
%                    'Thoracic_T05','Thoracic_T06','Thoracic_T07','Thoracic_T08',...
%                    'Thoracic_T09','Thoracic_T10','Thoracic_T11','Thoracic_T12'};
% Body.Spine2.Codes={'BP037','BP038','BP039','BP040',...
%                    'BP041','BP042','BP043','BP044',...
%                    'BP045','BP046','BP047','BP048'};
% Body.Spine2.BodyName='lower thoracic spine';
% %  spine 1: 
% Body.Spine1.Bones={'Lumbar_L1','Lumbar_L2','Lumbar_L3','Lumbar_L4','Lumbar_L5'};
% Body.Spine1.Codes={'BP049','BP050','BP051','BP052','BP053'};
% Body.Spine1.BodyName='lower lumbar spine';
% 

% % thorax
% Body.Thorax.Bones={'Thorax'};Body.Thorax.Codes={'BP071'};
% Body.Thorax.BodyName='upper thoracic spine';
% % right upper limb
% Body.Clavicle_R.Bones={'Clavicle_R'};Body.Clavicle_R.Codes={'BP087'};Body.Clavicle_R.BodyName='right clavicle';
% Body.Arm_R.Bones={'Humerus_R'};Body.Arm_R.Codes={'BP091'};Body.Arm_R.BodyName='right upper arm';
% Body.Forearm_R.Bones={'Ulna_R','Radius_R'};Body.Forearm_R.Codes={'BP093','BP095'};Body.Forearm_R.BodyName='right lower arm';
% Body.Hand_R.Bones={'Hand_R'};Body.Hand_R.Codes={'BP241'};Body.Hand_R.BodyName='right hand';
% % left upper limb
% Body.Clavicle_L.Bones={'Clavicle_L'};Body.Clavicle_L.Codes={'BP088'};Body.Clavicle_L.BodyName='left clavicle';
% Body.Arm_L.Bones={'Humerus_L'};Body.Arm_L.Codes={'BP092'};Body.Arm_L.BodyName='left upper arm';
% Body.Forearm_L.Bones={'Ulna_L','Radius_L'};Body.Forearm_L.Codes={'BP094','BP096'};Body.Forearm_L.BodyName='left lower arm';
% Body.Hand_L.Bones={'Hand_L'};Body.Hand_L.Codes={'BP242'};Body.Hand_L.BodyName='left hand';

% pelvis
Body.Pelvis.Bones={'Hip_R','Sacrum','Hip_L'};Body.Pelvis.Codes={'BP151','BP255','BP152'};
Body.Pelvis.BodyName='pelvis';
% right lower limb
Body.Thigh_R.Bones={'Femur_R'};Body.Thigh_R.Codes={'BP153'};Body.Thigh_R.BodyName='right thigh';
Body.Leg_R.Bones={'Tibia_R','Fibula_R'};Body.Leg_R.Codes={'BP157','BP159'};Body.Leg_R.BodyName='right lower leg';
Body.Foot_R.Bones={'Foot_R'};Body.Foot_R.Codes={'BP243'};Body.Foot_R.BodyName='right foot';
% left lower limb
Body.Thigh_L.Bones={'Femur_L'};Body.Thigh_L.Codes={'BP154'};Body.Thigh_L.BodyName='left thigh';
Body.Leg_L.Bones={'Tibia_L','Fibula_L'};Body.Leg_L.Codes={'BP158','BP160'};Body.Leg_L.BodyName='left lower leg';
Body.Foot_L.Bones={'Foot_L'};Body.Foot_L.Codes={'BP244'};Body.Foot_L.BodyName='left foot';
% skull
Body.Skull.Bones={'Skull'};Body.Skull.Codes={'BP251'};Body.Skull.BodyName='head'; 
% % spine 3: 
% Body.Spine3.Bones={'Cervical_C1','Cervical_C2','Cervical_C3','Cervical_C4',...
%                    'Cervical_C5','Cervical_C6','Cervical_C7'};
% Body.Spine3.Codes={'BP030','BP031','BP032','BP033',...
%                    'BP034','BP035','BP036'};
% Body.Spine3.BodyName='upper thoracic spine';
% % spine 2: thoracique 1 ? thoracique 12
% Body.Spine2.Bones={'Thoracic_T01','Thoracic_T02','Thoracic_T03','Thoracic_T04',...
%                    'Thoracic_T05','Thoracic_T06','Thoracic_T07','Thoracic_T08',...
%                    'Thoracic_T09','Thoracic_T10','Thoracic_T11','Thoracic_T12'};
% Body.Spine2.Codes={'BP037','BP038','BP039','BP040',...
%                    'BP041','BP042','BP043','BP044',...
%                    'BP045','BP046','BP047','BP048'};
% Body.Spine2.BodyName='lower thoracic spine';
%  spine 1: 
% Body.Spine1.Bones={'Lumbar_L1','Lumbar_L2','Lumbar_L3','Lumbar_L4','Lumbar_L5'};
% Body.Spine1.Codes={'BP049','BP050','BP051','BP052','BP053'};
% Body.Spine1.BodyName='lower lumbar spine';

% Body.Spine.Bones={'Lumbar_L1','Lumbar_L2','Lumbar_L3','Lumbar_L4','Lumbar_L5'};
% Body.Spine.Codes={'BP049','BP050','BP051','BP052','BP053'};
% Body.Spine.BodyName='lower lumbar spine';

Body.Cervical_C1.Bones={'Cervical_C1'};
Body.Cervical_C1.Codes={'BP030'};
Body.Cervical_C1.BodyName='Cervical_C1'; 

Body.Cervical_C2.Bones={'Cervical_C2'};
Body.Cervical_C2.Codes={'BP031'};
Body.Cervical_C2.BodyName='Cervical_C2'; 

Body.Cervical_C3.Bones={'Cervical_C3'};
Body.Cervical_C3.Codes={'BP032'};
Body.Cervical_C3.BodyName='Cervical_C3'; 

Body.Cervical_C4.Bones={'Cervical_C4'};
Body.Cervical_C4.Codes={'BP033'};
Body.Cervical_C4.BodyName='Cervical_C4'; 

Body.Cervical_C5.Bones={'Cervical_C5'};
Body.Cervical_C5.Codes={'BP034'};
Body.Cervical_C5.BodyName='Cervical_C5'; 

Body.Cervical_C6.Bones={'Cervical_C6'};
Body.Cervical_C6.Codes={'BP035'};
Body.Cervical_C6.BodyName='Cervical_C6'; 

Body.Cervical_C7.Bones={'Cervical_C7'};
Body.Cervical_C7.Codes={'BP036'};
Body.Cervical_C7.BodyName='Cervical_C7'; 

              
Body.Thoracic_T01.Bones={'Thoracic_T01'};
Body.Thoracic_T01.Codes={'BP037'};
Body.Thoracic_T01.BodyName='Thoracic_T01';             
               
Body.Thoracic_T02.Bones={'Thoracic_T02'};
Body.Thoracic_T02.Codes={'BP038'};
Body.Thoracic_T02.BodyName='Thoracic_T02';
               
Body.Thoracic_T03.Bones={'Thoracic_T03'};
Body.Thoracic_T03.Codes={'BP039'};
Body.Thoracic_T03.BodyName='Thoracic_T03';
               
Body.Thoracic_T04.Bones={'Thoracic_T04'};
Body.Thoracic_T04.Codes={'BP040'};
Body.Thoracic_T04.BodyName='Thoracic_T04';               
               
Body.Thoracic_T05.Bones={'Thoracic_T05'};
Body.Thoracic_T05.Codes={'BP041'};
Body.Thoracic_T05.BodyName='Thoracic_T05';
               
Body.Thoracic_T06.Bones={'Thoracic_T06'};
Body.Thoracic_T06.Codes={'BP042'};
Body.Thoracic_T06.BodyName='Thoracic_T06';
               
Body.Thoracic_T07.Bones={'Thoracic_T07'};
Body.Thoracic_T07.Codes={'BP043'};
Body.Thoracic_T07.BodyName='Thoracic_T07';

Body.Thoracic_T08.Bones={'Thoracic_T08'};
Body.Thoracic_T08.Codes={'BP044'};
Body.Thoracic_T08.BodyName='Thoracic_T08';

Body.Thoracic_T09.Bones={'Thoracic_T09'};
Body.Thoracic_T09.Codes={'BP045'};
Body.Thoracic_T09.BodyName='Thoracic_T09';

Body.Thoracic_T10.Bones={'Thoracic_T10'};
Body.Thoracic_T10.Codes={'BP046'};
Body.Thoracic_T10.BodyName='Thoracic_T10';

Body.Thoracic_T11.Bones={'Thoracic_T11'};
Body.Thoracic_T11.Codes={'BP047'};
Body.Thoracic_T11.BodyName='Thoracic_T11';

Body.Thoracic_T12.Bones={'Thoracic_T12'};
Body.Thoracic_T12.Codes={'BP048'};
Body.Thoracic_T12.BodyName='Thoracic_T12';

Body.Lumbar_L5.Bones={'Lumbar_L5'};
Body.Lumbar_L5.Codes={'BP053'};
Body.Lumbar_L5.BodyName='lumbar L5';

Body.Lumbar_L4.Bones={'Lumbar_L4'};
Body.Lumbar_L4.Codes={'BP052'};
Body.Lumbar_L4.BodyName='lumbar L4';

Body.Lumbar_L3.Bones={'Lumbar_L3'};
Body.Lumbar_L3.Codes={'BP051'};
Body.Lumbar_L3.BodyName='lumbar L3';

Body.Lumbar_L2.Bones={'Lumbar_L2'};
Body.Lumbar_L2.Codes={'BP050'};
Body.Lumbar_L2.BodyName='lumbar L2';

Body.Lumbar_L1.Bones={'Lumbar_L1'};
Body.Lumbar_L1.Codes={'BP049'};
Body.Lumbar_L1.BodyName='lumbar L1';

% Body.Spine.Bones={'Lumbar_L1','Lumbar_L2','Lumbar_L3','Lumbar_L4','Lumbar_L5','Thoracic_T01','Thoracic_T02','Thoracic_T03','Thoracic_T04',...
%                    'Thoracic_T05','Thoracic_T06','Thoracic_T07','Thoracic_T08',...
%                    'Thoracic_T09','Thoracic_T10','Thoracic_T11','Thoracic_T12','Cervical_C1','Cervical_C2','Cervical_C3','Cervical_C4',...
%                    'Cervical_C5','Cervical_C6','Cervical_C7'};
% Body.Spine.Codes={'BP049','BP050','BP051','BP052','BP053','BP037','BP038','BP039','BP040',...
%                    'BP041','BP042','BP043','BP044',...
%                    'BP045','BP046','BP047','BP048','BP030','BP031','BP032','BP033',...
%                    'BP034','BP035','BP036'};    
% Body.Spine.BodyName='spine';
% thorax
Body.Thorax.Bones={'Thorax'};Body.Thorax.Codes={'BP071'};
Body.Thorax.BodyName='upper thoracic spine';
% right upper limb
Body.Clavicle_R.Bones={'Clavicle_R'};Body.Clavicle_R.Codes={'BP087'};Body.Clavicle_R.BodyName='right clavicle';
Body.Arm_R.Bones={'Humerus_R'};Body.Arm_R.Codes={'BP091'};Body.Arm_R.BodyName='right upper arm';
Body.Forearm_R.Bones={'Ulna_R','Radius_R'};Body.Forearm_R.Codes={'BP093','BP095'};Body.Forearm_R.BodyName='right lower arm';
Body.Hand_R.Bones={'Hand_R'};Body.Hand_R.Codes={'BP241'};Body.Hand_R.BodyName='right hand';
% left upper limb
Body.Clavicle_L.Bones={'Clavicle_L'};Body.Clavicle_L.Codes={'BP088'};Body.Clavicle_L.BodyName='left clavicle';
Body.Arm_L.Bones={'Humerus_L'};Body.Arm_L.Codes={'BP092'};Body.Arm_L.BodyName='left upper arm';
Body.Forearm_L.Bones={'Ulna_L','Radius_L'};Body.Forearm_L.Codes={'BP094','BP096'};Body.Forearm_L.BodyName='left lower arm';
Body.Hand_L.Bones={'Hand_L'};Body.Hand_L.Codes={'BP242'};Body.Hand_L.BodyName='left hand';

%---save
file=[RepModel 'Piper.DefaultBodyStructure.xml'];
saveXml(Body,file);