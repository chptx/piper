function Body=BodyStructure
%BodyStructure.m define the body structure which is composed of a number of segments
%which are articulated by a joint. A segment can contain several bones.
%Body.SegmentName.Bones: names of the bones for the segment
%Body.SegmentName.Codes: codes for the bones
%
% Exemple
% Body.Pelvis.Bones={'Hip_R','Sacrum','Hip_L'};
% Body.Pelvis.Codes={'BP151','BP255','BP152'};
%
%
% Xuguang Wang, IFSTTAR
% 15 Avril 2016
%
%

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
% spine 1: cervical 1 ? cervical 4
Body.Spine3.Bones={'Cervical_C1','Cervical_C2','Cervical_C3','Cervical_C4',...
                   'Cervical_C5','Cervical_C6','Cervical_C7'};
Body.Spine3.Codes={'BP030','BP031','BP032','BP033',...
                   'BP034','BP035','BP036'};
Body.Spine3.BodyName='upper thoracic spine';
% spine 2: thoracique 1 ? thoracique 12
Body.Spine2.Bones={'Thoracic_T01','Thoracic_T02','Thoracic_T03','Thoracic_T04',...
                   'Thoracic_T05','Thoracic_T06','Thoracic_T07','Thoracic_T08',...
                   'Thoracic_T09','Thoracic_T10','Thoracic_T11','Thoracic_T12'};
Body.Spine2.Codes={'BP037','BP038','BP039','BP040',...
                   'BP041','BP042','BP043','BP044',...
                   'BP045','BP046','BP047','BP048'};
Body.Spine2.BodyName='lower thoracic spine';
%  spine 3: 
Body.Spine1.Bones={'Lumbar_L1','Lumbar_L2','Lumbar_L3','Lumbar_L4','Lumbar_L5'};
Body.Spine1.Codes={'BP049','BP050','BP051','BP052','BP053'};
Body.Spine1.BodyName='lower lumbar spine';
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

end
