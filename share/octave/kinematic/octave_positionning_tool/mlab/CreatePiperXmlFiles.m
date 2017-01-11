function CreatePiperXmlFiles
%CreatePiperXmlFiles create all piper model related xml files

%-- define path
%Racine='C:\Users\wang.PBRO-14-031\Documents\MATLAB\Guillaume\';
Racine='D:\pacquaut\Documents\octave_positionning_tool\';
RepMlab=[Racine 'mlab\'];
RepStl=[Racine 'Data\Templates\Scan\'];
RepModel=[RepMlab 'kinematic\'];
RepRPx=[Racine 'Data\RPx\'];

%--add path
addpath([RepMlab 'loadsave\']); 
%addpath([RepMlab 'model.kinematic\']); 

%--subject to be visualized
Subject='CCTs635'; ext='.bin.stl';

%------------------------------------------------------------------------------------------------------
% ---generate piper model.kinematic model
model.name='piper';
model.filemngt.dim.ext='.exp';
model.filemngt.dim.function='compute_ramsis_dim' ;
model.filemngt.mvt.ext='.rmr';
model.filemngt.mvt.function='loadrmr' ;
model.filemngt.mvt.savefunction='savermr' ;

model.kinematic.GHZ.ref_joint='';
model.kinematic.GHZ.perm1='1 2 3';
model.kinematic.GHZ.offset='0 0 0';
model.kinematic.GHZ.rotation='+rz+rx+ry';
model.kinematic.GHZ.perm2='1 2 3';
model.kinematic.GHZ.BodyName='pelvis';
model.kinematic.GHZ.ShortBodyName='BEC';
model.kinematic.GHZ.JointName='pelvis joint';
model.kinematic.GHZ.BodyColor='1 0 1';

%spine
model.kinematic.L5.ref_joint='GHZ';
model.kinematic.L5.perm1='1 2 3';
model.kinematic.L5.offset='0 0 0';
model.kinematic.L5.rotation='+rz+rx+ry';
model.kinematic.L5.perm2='1 2 3';
model.kinematic.L5.BodyName='lumbar L5 spine';
model.kinematic.L5.ShortBodyName='L5';
model.kinematic.L5.JointName='lumbar L5 spine joint';
model.kinematic.L5.BodyColor='0.8 0.8 0.8';

model.kinematic.L4.ref_joint='L5';
model.kinematic.L4.perm1='1 2 3';
model.kinematic.L4.offset='0 0 0';
model.kinematic.L4.rotation='+rz+rx+ry';
model.kinematic.L4.perm2='1 2 3';
model.kinematic.L4.BodyName='lumbar L4 spine';
model.kinematic.L4.ShortBodyName='L4';
model.kinematic.L4.JointName='lumbar L4 spine joint';
model.kinematic.L4.BodyColor='0.8 0.8 0.8';

model.kinematic.L3.ref_joint='L4';
model.kinematic.L3.perm1='1 2 3';
model.kinematic.L3.offset='0 0 0';
model.kinematic.L3.rotation='+rz+rx+ry';
model.kinematic.L3.perm2='1 2 3';
model.kinematic.L3.BodyName='lumbar L3 spine';
model.kinematic.L3.ShortBodyName='L3';
model.kinematic.L3.JointName='lumbar L3 spine joint';
model.kinematic.L3.BodyColor='0.8 0.8 0.8';

model.kinematic.L2.ref_joint='L3';
model.kinematic.L2.perm1='1 2 3';
model.kinematic.L2.offset='0 0 0';
model.kinematic.L2.rotation='+rz+rx+ry';
model.kinematic.L2.perm2='1 2 3';
model.kinematic.L2.BodyName='lumbar L2 spine';
model.kinematic.L2.ShortBodyName='L2';
model.kinematic.L2.JointName='lumbar L2 spine joint';
model.kinematic.L2.BodyColor='0.8 0.8 0.8';

model.kinematic.L1.ref_joint='L2';
model.kinematic.L1.perm1='1 2 3';
model.kinematic.L1.offset='0 0 0';
model.kinematic.L1.rotation='+rz+rx+ry';
model.kinematic.L1.perm2='1 2 3';
model.kinematic.L1.BodyName='lumbar L1 spine';
model.kinematic.L1.ShortBodyName='L1';
model.kinematic.L1.JointName='lumbar L1 spine joint';
model.kinematic.L1.BodyColor='0.8 0.8 0.8';

model.kinematic.T12.ref_joint='L1';
model.kinematic.T12.perm1='1 2 3';
model.kinematic.T12.offset='0 0 0';
model.kinematic.T12.rotation='+rz+rx+ry';
model.kinematic.T12.perm2='1 2 3';
model.kinematic.T12.BodyName='thoracic T12 spine';
model.kinematic.T12.ShortBodyName='T12';
model.kinematic.T12.JointName='thoracic T12 spine joint';
model.kinematic.T12.BodyColor='0.8 0.8 0.8';

model.kinematic.T11.ref_joint='T12';
model.kinematic.T11.perm1='1 2 3';
model.kinematic.T11.offset='0 0 0';
model.kinematic.T11.rotation='+rz+rx+ry';
model.kinematic.T11.perm2='1 2 3';
model.kinematic.T11.BodyName='thoracic T12 spine';
model.kinematic.T11.ShortBodyName='T12';
model.kinematic.T11.JointName='thoracic T12 spine joint';
model.kinematic.T11.BodyColor='0.8 0.8 0.8';

model.kinematic.T10.ref_joint='T11';
model.kinematic.T10.perm1='1 2 3';
model.kinematic.T10.offset='0 0 0';
model.kinematic.T10.rotation='+rz+rx+ry';
model.kinematic.T10.perm2='1 2 3';
model.kinematic.T10.BodyName='thoracic T10 spine';
model.kinematic.T10.ShortBodyName='T10';
model.kinematic.T10.JointName='thoracic T10 spine joint';
model.kinematic.T10.BodyColor='0.8 0.8 0.8';

model.kinematic.T09.ref_joint='T10';
model.kinematic.T09.perm1='1 2 3';
model.kinematic.T09.offset='0 0 0';
model.kinematic.T09.rotation='+rz+rx+ry';
model.kinematic.T09.perm2='1 2 3';
model.kinematic.T09.BodyName='thoracic T09 spine';
model.kinematic.T09.ShortBodyName='T09';
model.kinematic.T09.JointName='thoracic T09 spine joint';
model.kinematic.T09.BodyColor='0.8 0.8 0.8';

model.kinematic.T08.ref_joint='T09';
model.kinematic.T08.perm1='1 2 3';
model.kinematic.T08.offset='0 0 0';
model.kinematic.T08.rotation='+rz+rx+ry';
model.kinematic.T08.perm2='1 2 3';
model.kinematic.T08.BodyName='thoracic T08 spine';
model.kinematic.T08.ShortBodyName='T08';
model.kinematic.T08.JointName='thoracic T08 spine joint';
model.kinematic.T08.BodyColor='0.8 0.8 0.8';

model.kinematic.T07.ref_joint='T08';
model.kinematic.T07.perm1='1 2 3';
model.kinematic.T07.offset='0 0 0';
model.kinematic.T07.rotation='+rz+rx+ry';
model.kinematic.T07.perm2='1 2 3';
model.kinematic.T07.BodyName='thoracic T07 spine';
model.kinematic.T07.ShortBodyName='T07';
model.kinematic.T07.JointName='thoracic T07 spine joint';
model.kinematic.T07.BodyColor='0.8 0.8 0.8';

model.kinematic.T06.ref_joint='T07';
model.kinematic.T06.perm1='1 2 3';
model.kinematic.T06.offset='0 0 0';
model.kinematic.T06.rotation='+rz+rx+ry';
model.kinematic.T06.perm2='1 2 3';
model.kinematic.T06.BodyName='thoracic T06 spine';
model.kinematic.T06.ShortBodyName='T06';
model.kinematic.T06.JointName='thoracic T06 spine joint';
model.kinematic.T06.BodyColor='0.8 0.8 0.8';

model.kinematic.T05.ref_joint='T06';
model.kinematic.T05.perm1='1 2 3';
model.kinematic.T05.offset='0 0 0';
model.kinematic.T05.rotation='+rz+rx+ry';
model.kinematic.T05.perm2='1 2 3';
model.kinematic.T05.BodyName='thoracic T05 spine';
model.kinematic.T05.ShortBodyName='T05';
model.kinematic.T05.JointName='thoracic T05 spine joint';
model.kinematic.T05.BodyColor='0.8 0.8 0.8';

model.kinematic.T04.ref_joint='T05';
model.kinematic.T04.perm1='1 2 3';
model.kinematic.T04.offset='0 0 0';
model.kinematic.T04.rotation='+rz+rx+ry';
model.kinematic.T04.perm2='1 2 3';
model.kinematic.T04.BodyName='thoracic T04 spine';
model.kinematic.T04.ShortBodyName='T04';
model.kinematic.T04.JointName='thoracic T04 spine joint';
model.kinematic.T04.BodyColor='0.8 0.8 0.8';

model.kinematic.T03.ref_joint='T04';
model.kinematic.T03.perm1='1 2 3';
model.kinematic.T03.offset='0 0 0';
model.kinematic.T03.rotation='+rz+rx+ry';
model.kinematic.T03.perm2='1 2 3';
model.kinematic.T03.BodyName='thoracic T03 spine';
model.kinematic.T03.ShortBodyName='T03';
model.kinematic.T03.JointName='thoracic T03 spine joint';
model.kinematic.T03.BodyColor='0.8 0.8 0.8';

model.kinematic.T02.ref_joint='T03';
model.kinematic.T02.perm1='1 2 3';
model.kinematic.T02.offset='0 0 0';
model.kinematic.T02.rotation='+rz+rx+ry';
model.kinematic.T02.perm2='1 2 3';
model.kinematic.T02.BodyName='thoracic T02 spine';
model.kinematic.T02.ShortBodyName='T02';
model.kinematic.T02.JointName='thoracic T02 spine joint';
model.kinematic.T02.BodyColor='0.8 0.8 0.8';

model.kinematic.T01.ref_joint='T02';
model.kinematic.T01.perm1='1 2 3';
model.kinematic.T01.offset='0 0 0';
model.kinematic.T01.rotation='+rz+rx+ry';
model.kinematic.T01.perm2='1 2 3';
model.kinematic.T01.BodyName='thoracic T01 spine';
model.kinematic.T01.ShortBodyName='T01';
model.kinematic.T01.JointName='thoracic T01 spine joint';
model.kinematic.T01.BodyColor='0.8 0.8 0.8';

model.kinematic.C7.ref_joint='T01';
model.kinematic.C7.perm1='1 2 3';
model.kinematic.C7.offset='0 0 0';
model.kinematic.C7.rotation='+rz+rx+ry';
model.kinematic.C7.perm2='1 2 3';
model.kinematic.C7.BodyName='cervical C7 spine';
model.kinematic.C7.ShortBodyName='C7';
model.kinematic.C7.JointName='cervical C7 spine joint';
model.kinematic.C7.BodyColor='0.8 0.8 0.8';

model.kinematic.C6.ref_joint='C7';
model.kinematic.C6.perm1='1 2 3';
model.kinematic.C6.offset='0 0 0';
model.kinematic.C6.rotation='+rz+rx+ry';
model.kinematic.C6.perm2='1 2 3';
model.kinematic.C6.BodyName='cervical C6 spine';
model.kinematic.C6.ShortBodyName='C6';
model.kinematic.C6.JointName='cervical C6 spine joint';
model.kinematic.C6.BodyColor='0.8 0.8 0.8';

model.kinematic.C5.ref_joint='C6';
model.kinematic.C5.perm1='1 2 3';
model.kinematic.C5.offset='0 0 0';
model.kinematic.C5.rotation='+rz+rx+ry';
model.kinematic.C5.perm2='1 2 3';
model.kinematic.C5.BodyName='cervical C5 spine';
model.kinematic.C5.ShortBodyName='C5';
model.kinematic.C5.JointName='cervical C5 spine joint';
model.kinematic.C5.BodyColor='0.8 0.8 0.8';

model.kinematic.C4.ref_joint='C5';
model.kinematic.C4.perm1='1 2 3';
model.kinematic.C4.offset='0 0 0';
model.kinematic.C4.rotation='+rz+rx+ry';
model.kinematic.C4.perm2='1 2 3';
model.kinematic.C4.BodyName='cervical C4 spine';
model.kinematic.C4.ShortBodyName='C4';
model.kinematic.C4.JointName='cervical C4 spine joint';
model.kinematic.C4.BodyColor='0.8 0.8 0.8';

model.kinematic.C3.ref_joint='C4';
model.kinematic.C3.perm1='1 2 3';
model.kinematic.C3.offset='0 0 0';
model.kinematic.C3.rotation='+rz+rx+ry';
model.kinematic.C3.perm2='1 2 3';
model.kinematic.C3.BodyName='cervical C3 spine';
model.kinematic.C3.ShortBodyName='C3';
model.kinematic.C3.JointName='cervical C3 spine joint';
model.kinematic.C3.BodyColor='0.8 0.8 0.8';

model.kinematic.C2.ref_joint='C3';
model.kinematic.C2.perm1='1 2 3';
model.kinematic.C2.offset='0 0 0';
model.kinematic.C2.rotation='+rz+rx+ry';
model.kinematic.C2.perm2='1 2 3';
model.kinematic.C2.BodyName='cervical C2 spine';
model.kinematic.C2.ShortBodyName='C2';
model.kinematic.C2.JointName='cervical C2 spine joint';
model.kinematic.C2.BodyColor='0.8 0.8 0.8';

model.kinematic.C1.ref_joint='C2';
model.kinematic.C1.perm1='1 2 3';
model.kinematic.C1.offset='0 0 0';
model.kinematic.C1.rotation='+rz+rx+ry';
model.kinematic.C1.perm2='1 2 3';
model.kinematic.C1.BodyName='cervical C1 spine';
model.kinematic.C1.ShortBodyName='C1';
model.kinematic.C1.JointName='cervical C1 spine joint';
model.kinematic.C1.BodyColor='0.8 0.8 0.8';


%right leg
model.kinematic.GHUR.ref_joint='GHZ';
model.kinematic.GHUR.perm1='1 2 3';
model.kinematic.GHUR.offset='0 0 0';
model.kinematic.GHUR.rotation='+rz+rx+ry';
model.kinematic.GHUR.perm2='1 2 3';
model.kinematic.GHUR.BodyName='right thigh';
model.kinematic.GHUR.ShortBodyName='OSR';
model.kinematic.GHUR.JointName='right hip joint';
model.kinematic.GHUR.BodyColor='0.8 0.8 0.8';

model.kinematic.GKNR.ref_joint='GHUR';
model.kinematic.GKNR.perm1='1 2 3';
model.kinematic.GKNR.offset='0 0 0';
model.kinematic.GKNR.rotation='+rz+rx+ry';
model.kinematic.GKNR.perm2='1 2 3';
model.kinematic.GKNR.BodyName='right lower leg';
model.kinematic.GKNR.ShortBodyName='USR';
model.kinematic.GKNR.JointName='right knee joint';
model.kinematic.GKNR.BodyColor='0.8 0.8 0.8';

model.kinematic.GSPR.ref_joint='GKNR';
model.kinematic.GSPR.perm1='1 2 3';
model.kinematic.GSPR.offset='0 0 0';
model.kinematic.GSPR.rotation='+rz+rx+ry';
model.kinematic.GSPR.perm2='1 2 3';
model.kinematic.GSPR.BodyName='right foot';
model.kinematic.GSPR.ShortBodyName='FUR';
model.kinematic.GSPR.JointName='right ankle joint';
model.kinematic.GSPR.BodyColor='0.8 0.8 0.8';

%Left leg
model.kinematic.GHUL.ref_joint='GHZ';
model.kinematic.GHUL.perm1='1 2 3';
model.kinematic.GHUL.offset='0 0 0';
model.kinematic.GHUL.rotation='+rz+rx+ry';
model.kinematic.GHUL.perm2='1 2 3';
model.kinematic.GHUL.BodyName='left thigh';
model.kinematic.GHUL.ShortBodyName='OSL';
model.kinematic.GHUL.JointName='left hip joint';
model.kinematic.GHUL.BodyColor='0.8 0.8 0.8';

model.kinematic.GKNL.ref_joint='GHUL';
model.kinematic.GKNL.perm1='1 2 3';
model.kinematic.GKNL.offset='0 0 0';
model.kinematic.GKNL.rotation='+rz+rx+ry';
model.kinematic.GKNL.perm2='1 2 3';
model.kinematic.GKNL.BodyName='left lower leg';
model.kinematic.GKNL.ShortBodyName='USL';
model.kinematic.GKNL.JointName='left knee joint';
model.kinematic.GKNL.BodyColor='0.8 0.8 0.8';

model.kinematic.GSPL.ref_joint='GKNL';
model.kinematic.GSPL.perm1='1 2 3';
model.kinematic.GSPL.offset='0 0 0';
model.kinematic.GSPL.rotation='+rz+rx+ry';
model.kinematic.GSPL.perm2='1 2 3';
model.kinematic.GSPL.BodyName='left foot';
model.kinematic.GSPL.ShortBodyName='FUL';
model.kinematic.GSPL.JointName='left ankle joint';
model.kinematic.GSPL.BodyColor='0.8 0.8 0.8';

%Clavicle right
model.kinematic.GSBR.ref_joint='T01';
model.kinematic.GSBR.perm1='1 2 3';
model.kinematic.GSBR.offset='0 0 0';
model.kinematic.GSBR.rotation='+rz+rx+ry';
model.kinematic.GSBR.perm2='1 2 3';
model.kinematic.GSBR.BodyName='right clavicle';
model.kinematic.GSBR.ShortBodyName='SBR';
model.kinematic.GSBR.JointName='right clavicle joint';
model.kinematic.GSBR.BodyColor='0.8 0.8 0.8';

%arm right
model.kinematic.GSR.ref_joint='GSBR';
model.kinematic.GSR.perm1='1 2 3';
model.kinematic.GSR.offset='0 0 0';
model.kinematic.GSR.rotation='+rz+rx+ry';
model.kinematic.GSR.perm2='1 2 3';
model.kinematic.GSR.BodyName='right upper arm';
model.kinematic.GSR.ShortBodyName='OAR';
model.kinematic.GSR.JointName='right shoulder joint';
model.kinematic.GSR.BodyColor='0.8 0.8 0.8';

model.kinematic.GELR.ref_joint='GSR';
model.kinematic.GELR.perm1='1 2 3';
model.kinematic.GELR.offset='0 0 0';
model.kinematic.GELR.rotation='+rz+rx+ry';
model.kinematic.GELR.perm2='1 2 3';
model.kinematic.GELR.BodyName='right lower arm';
model.kinematic.GELR.ShortBodyName='UAR';
model.kinematic.GELR.JointName='right elbow joint';
model.kinematic.GELR.BodyColor='0.8 0.8 0.8';

model.kinematic.GHAR.ref_joint='GELR';
model.kinematic.GHAR.perm1='1 2 3';
model.kinematic.GHAR.offset='0 0 0';
model.kinematic.GHAR.rotation='+rz+rx+ry';
model.kinematic.GHAR.perm2='1 2 3';
model.kinematic.GHAR.BodyName='right hand';
model.kinematic.GHAR.ShortBodyName='HAR';
model.kinematic.GHAR.JointName='right wrist joint';
model.kinematic.GHAR.BodyColor='0.8 0.8 0.8';

%Clavicle left
model.kinematic.GSBL.ref_joint='T01';
model.kinematic.GSBL.perm1='1 2 3';
model.kinematic.GSBL.offset='0 0 0';
model.kinematic.GSBL.rotation='+rz+rx+ry';
model.kinematic.GSBL.perm2='1 2 3';
model.kinematic.GSBL.BodyName='left clavicle';
model.kinematic.GSBL.ShortBodyName='SBL';
model.kinematic.GSBL.JointName='left clavicle joint';
model.kinematic.GSBL.BodyColor='0.8 0.8 0.8';

%arm left
model.kinematic.GSL.ref_joint='GSBL';
model.kinematic.GSL.perm1='1 2 3';
model.kinematic.GSL.offset='0 0 0';
model.kinematic.GSL.rotation='+rz+rx+ry';
model.kinematic.GSL.perm2='1 2 3';
model.kinematic.GSL.BodyName='left upper arm';
model.kinematic.GSL.ShortBodyName='OAL';
model.kinematic.GSL.JointName='left shoulder joint';
model.kinematic.GSL.BodyColor='0.8 0.8 0.8';

model.kinematic.GELL.ref_joint='GSL';
model.kinematic.GELL.perm1='1 2 3';
model.kinematic.GELL.offset='0 0 0';
model.kinematic.GELL.rotation='+rz+rx+ry';
model.kinematic.GELL.perm2='1 2 3';
model.kinematic.GELL.BodyName='left lower arm';
model.kinematic.GELL.ShortBodyName='UAL';
model.kinematic.GELL.JointName='left elbow joint';
model.kinematic.GELL.BodyColor='0.8 0.8 0.8';

model.kinematic.GHAL.ref_joint='GELL';
model.kinematic.GHAL.perm1='1 2 3';
model.kinematic.GHAL.offset='0 0 0';
model.kinematic.GHAL.rotation='+rz+rx+ry';
model.kinematic.GHAL.perm2='1 2 3';
model.kinematic.GHAL.BodyName='left hand';
model.kinematic.GHAL.ShortBodyName='HAL';
model.kinematic.GHAL.JointName='left wrist joint';
model.kinematic.GHAL.BodyColor='0.8 0.8 0.8';



%Pelvis
model.RangeOfMotion{1}.Name='GHZ';
model.RangeOfMotion{1}.Dof{1}.Name='x';
model.RangeOfMotion{1}.Dof{1}.RoM='-Inf Inf';
model.RangeOfMotion{1}.Dof{2}.Name='y';
model.RangeOfMotion{1}.Dof{2}.RoM='-Inf Inf';
model.RangeOfMotion{1}.Dof{3}.Name='z';
model.RangeOfMotion{1}.Dof{3}.RoM='-Inf Inf';
model.RangeOfMotion{1}.Dof{4}.Name='rx';
model.RangeOfMotion{1}.Dof{4}.RoM='-Inf Inf';
model.RangeOfMotion{1}.Dof{5}.Name='ry';
model.RangeOfMotion{1}.Dof{5}.RoM='-Inf Inf';
model.RangeOfMotion{1}.Dof{6}.Name='rz';
model.RangeOfMotion{1}.Dof{6}.RoM='-Inf Inf';

%Lumbar
model.RangeOfMotion{2}.Name='L5';
model.RangeOfMotion{2}.Dof{1}.Name='rx';
model.RangeOfMotion{2}.Dof{1}.RoM='-Inf Inf';
model.RangeOfMotion{2}.Dof{2}.Name='ry';
model.RangeOfMotion{2}.Dof{2}.RoM='-Inf Inf';
model.RangeOfMotion{2}.Dof{3}.Name='rz';
model.RangeOfMotion{2}.Dof{3}.RoM='-Inf Inf';

%Lumbar
model.RangeOfMotion{3}.Name='L4';
model.RangeOfMotion{3}.Dof{1}.Name='rx';
model.RangeOfMotion{3}.Dof{1}.RoM='-Inf Inf';
model.RangeOfMotion{3}.Dof{2}.Name='ry';
model.RangeOfMotion{3}.Dof{2}.RoM='-Inf Inf';
model.RangeOfMotion{3}.Dof{3}.Name='rz';
model.RangeOfMotion{3}.Dof{3}.RoM='-Inf Inf';

%Lumbar
model.RangeOfMotion{4}.Name='L3';
model.RangeOfMotion{4}.Dof{1}.Name='rx';
model.RangeOfMotion{4}.Dof{1}.RoM='-Inf Inf';
model.RangeOfMotion{4}.Dof{2}.Name='ry';
model.RangeOfMotion{4}.Dof{2}.RoM='-Inf Inf';
model.RangeOfMotion{4}.Dof{3}.Name='rz';
model.RangeOfMotion{4}.Dof{3}.RoM='-Inf Inf';
%Lumbar
model.RangeOfMotion{5}.Name='L2';
model.RangeOfMotion{5}.Dof{1}.Name='rx';
model.RangeOfMotion{5}.Dof{1}.RoM='-Inf Inf';
model.RangeOfMotion{5}.Dof{2}.Name='ry';
model.RangeOfMotion{5}.Dof{2}.RoM='-Inf Inf';
model.RangeOfMotion{5}.Dof{3}.Name='rz';
model.RangeOfMotion{5}.Dof{3}.RoM='-Inf Inf';

%Lumbar
model.RangeOfMotion{6}.Name='L1';
model.RangeOfMotion{6}.Dof{1}.Name='rx';
model.RangeOfMotion{6}.Dof{1}.RoM='-Inf Inf';
model.RangeOfMotion{6}.Dof{2}.Name='ry';
model.RangeOfMotion{6}.Dof{2}.RoM='-Inf Inf';
model.RangeOfMotion{6}.Dof{3}.Name='rz';
model.RangeOfMotion{6}.Dof{3}.RoM='-Inf Inf';

%Thoracic
model.RangeOfMotion{7}.Name='T12';
model.RangeOfMotion{7}.Dof{1}.Name='rx';
model.RangeOfMotion{7}.Dof{1}.RoM='-Inf Inf';
model.RangeOfMotion{7}.Dof{2}.Name='ry';
model.RangeOfMotion{7}.Dof{2}.RoM='-Inf Inf';
model.RangeOfMotion{7}.Dof{3}.Name='rz';
model.RangeOfMotion{7}.Dof{3}.RoM='-Inf Inf';

%Thoracic
model.RangeOfMotion{8}.Name='T11';
model.RangeOfMotion{8}.Dof{1}.Name='rx';
model.RangeOfMotion{8}.Dof{1}.RoM='-Inf Inf';
model.RangeOfMotion{8}.Dof{2}.Name='ry';
model.RangeOfMotion{8}.Dof{2}.RoM='-Inf Inf';
model.RangeOfMotion{8}.Dof{3}.Name='rz';
model.RangeOfMotion{8}.Dof{3}.RoM='-Inf Inf';

%Thoracic
model.RangeOfMotion{9}.Name='T10';
model.RangeOfMotion{9}.Dof{1}.Name='rx';
model.RangeOfMotion{9}.Dof{1}.RoM='-Inf Inf';
model.RangeOfMotion{9}.Dof{2}.Name='ry';
model.RangeOfMotion{9}.Dof{2}.RoM='-Inf Inf';
model.RangeOfMotion{9}.Dof{3}.Name='rz';
model.RangeOfMotion{9}.Dof{3}.RoM='-Inf Inf';

%Thoracic
model.RangeOfMotion{10}.Name='T09';
model.RangeOfMotion{10}.Dof{1}.Name='rx';
model.RangeOfMotion{10}.Dof{1}.RoM='-Inf Inf';
model.RangeOfMotion{10}.Dof{2}.Name='ry';
model.RangeOfMotion{10}.Dof{2}.RoM='-Inf Inf';
model.RangeOfMotion{10}.Dof{3}.Name='rz';
model.RangeOfMotion{10}.Dof{3}.RoM='-Inf Inf';

%Thoracic
model.RangeOfMotion{11}.Name='T08';
model.RangeOfMotion{11}.Dof{1}.Name='rx';
model.RangeOfMotion{11}.Dof{1}.RoM='-Inf Inf';
model.RangeOfMotion{11}.Dof{2}.Name='ry';
model.RangeOfMotion{11}.Dof{2}.RoM='-Inf Inf';
model.RangeOfMotion{11}.Dof{3}.Name='rz';
model.RangeOfMotion{11}.Dof{3}.RoM='-Inf Inf';

%Thoracic
model.RangeOfMotion{12}.Name='T07';
model.RangeOfMotion{12}.Dof{1}.Name='rx';
model.RangeOfMotion{12}.Dof{1}.RoM='-Inf Inf';
model.RangeOfMotion{12}.Dof{2}.Name='ry';
model.RangeOfMotion{12}.Dof{2}.RoM='-Inf Inf';
model.RangeOfMotion{12}.Dof{3}.Name='rz';
model.RangeOfMotion{12}.Dof{3}.RoM='-Inf Inf';

%Thoracic
model.RangeOfMotion{13}.Name='T06';
model.RangeOfMotion{13}.Dof{1}.Name='rx';
model.RangeOfMotion{13}.Dof{1}.RoM='-Inf Inf';
model.RangeOfMotion{13}.Dof{2}.Name='ry';
model.RangeOfMotion{13}.Dof{2}.RoM='-Inf Inf';
model.RangeOfMotion{13}.Dof{3}.Name='rz';
model.RangeOfMotion{13}.Dof{3}.RoM='-Inf Inf';

%Thoracic
model.RangeOfMotion{14}.Name='T05';
model.RangeOfMotion{14}.Dof{1}.Name='rx';
model.RangeOfMotion{14}.Dof{1}.RoM='-Inf Inf';
model.RangeOfMotion{14}.Dof{2}.Name='ry';
model.RangeOfMotion{14}.Dof{2}.RoM='-Inf Inf';
model.RangeOfMotion{14}.Dof{3}.Name='rz';
model.RangeOfMotion{14}.Dof{3}.RoM='-Inf Inf';

%Thoracic
model.RangeOfMotion{15}.Name='T04';
model.RangeOfMotion{15}.Dof{1}.Name='rx';
model.RangeOfMotion{15}.Dof{1}.RoM='-Inf Inf';
model.RangeOfMotion{15}.Dof{2}.Name='ry';
model.RangeOfMotion{15}.Dof{2}.RoM='-Inf Inf';
model.RangeOfMotion{15}.Dof{3}.Name='rz';
model.RangeOfMotion{15}.Dof{3}.RoM='-Inf Inf';

%Thoracic
model.RangeOfMotion{16}.Name='T03';
model.RangeOfMotion{16}.Dof{1}.Name='rx';
model.RangeOfMotion{16}.Dof{1}.RoM='-Inf Inf';
model.RangeOfMotion{16}.Dof{2}.Name='ry';
model.RangeOfMotion{16}.Dof{2}.RoM='-Inf Inf';
model.RangeOfMotion{16}.Dof{3}.Name='rz';
model.RangeOfMotion{16}.Dof{3}.RoM='-Inf Inf';

%Thoracic
model.RangeOfMotion{17}.Name='T02';
model.RangeOfMotion{17}.Dof{1}.Name='rx';
model.RangeOfMotion{17}.Dof{1}.RoM='-Inf Inf';
model.RangeOfMotion{17}.Dof{2}.Name='ry';
model.RangeOfMotion{17}.Dof{2}.RoM='-Inf Inf';
model.RangeOfMotion{17}.Dof{3}.Name='rz';
model.RangeOfMotion{17}.Dof{3}.RoM='-Inf Inf';

%Thoracic
model.RangeOfMotion{18}.Name='T01';
model.RangeOfMotion{18}.Dof{1}.Name='rx';
model.RangeOfMotion{18}.Dof{1}.RoM='-Inf Inf';
model.RangeOfMotion{18}.Dof{2}.Name='ry';
model.RangeOfMotion{18}.Dof{2}.RoM='-Inf Inf';
model.RangeOfMotion{18}.Dof{3}.Name='rz';
model.RangeOfMotion{18}.Dof{3}.RoM='-Inf Inf';


%Cervical
model.RangeOfMotion{19}.Name='C7';
model.RangeOfMotion{19}.Dof{1}.Name='rx';
model.RangeOfMotion{19}.Dof{1}.RoM='-Inf Inf';
model.RangeOfMotion{19}.Dof{2}.Name='ry';
model.RangeOfMotion{19}.Dof{2}.RoM='-Inf Inf';
model.RangeOfMotion{19}.Dof{3}.Name='rz';
model.RangeOfMotion{19}.Dof{3}.RoM='-Inf Inf';

%Cervical
model.RangeOfMotion{20}.Name='C6';
model.RangeOfMotion{20}.Dof{1}.Name='rx';
model.RangeOfMotion{20}.Dof{1}.RoM='-Inf Inf';
model.RangeOfMotion{20}.Dof{2}.Name='ry';
model.RangeOfMotion{20}.Dof{2}.RoM='-Inf Inf';
model.RangeOfMotion{20}.Dof{3}.Name='rz';
model.RangeOfMotion{20}.Dof{3}.RoM='-Inf Inf';

%Cervical
model.RangeOfMotion{21}.Name='C5';
model.RangeOfMotion{21}.Dof{1}.Name='rx';
model.RangeOfMotion{21}.Dof{1}.RoM='-Inf Inf';
model.RangeOfMotion{21}.Dof{2}.Name='ry';
model.RangeOfMotion{21}.Dof{2}.RoM='-Inf Inf';
model.RangeOfMotion{21}.Dof{3}.Name='rz';
model.RangeOfMotion{21}.Dof{3}.RoM='-Inf Inf';

%Cervical
model.RangeOfMotion{22}.Name='C4';
model.RangeOfMotion{22}.Dof{1}.Name='rx';
model.RangeOfMotion{22}.Dof{1}.RoM='-Inf Inf';
model.RangeOfMotion{22}.Dof{2}.Name='ry';
model.RangeOfMotion{22}.Dof{2}.RoM='-Inf Inf';
model.RangeOfMotion{22}.Dof{3}.Name='rz';
model.RangeOfMotion{22}.Dof{3}.RoM='-Inf Inf';

%Cervical
model.RangeOfMotion{23}.Name='C3';
model.RangeOfMotion{23}.Dof{1}.Name='rx';
model.RangeOfMotion{23}.Dof{1}.RoM='-Inf Inf';
model.RangeOfMotion{23}.Dof{2}.Name='ry';
model.RangeOfMotion{23}.Dof{2}.RoM='-Inf Inf';
model.RangeOfMotion{23}.Dof{3}.Name='rz';
model.RangeOfMotion{23}.Dof{3}.RoM='-Inf Inf';

%Cervical
model.RangeOfMotion{24}.Name='C2';
model.RangeOfMotion{24}.Dof{1}.Name='rx';
model.RangeOfMotion{24}.Dof{1}.RoM='-Inf Inf';
model.RangeOfMotion{24}.Dof{2}.Name='ry';
model.RangeOfMotion{24}.Dof{2}.RoM='-Inf Inf';
model.RangeOfMotion{24}.Dof{3}.Name='rz';
model.RangeOfMotion{24}.Dof{3}.RoM='-Inf Inf';

%Cervical
model.RangeOfMotion{25}.Name='C1';
model.RangeOfMotion{25}.Dof{1}.Name='rx';
model.RangeOfMotion{25}.Dof{1}.RoM='-Inf Inf';
model.RangeOfMotion{25}.Dof{2}.Name='ry';
model.RangeOfMotion{25}.Dof{2}.RoM='-Inf Inf';
model.RangeOfMotion{25}.Dof{3}.Name='rz';
model.RangeOfMotion{25}.Dof{3}.RoM='-Inf Inf';

% right leg
model.RangeOfMotion{26}.Name='GHUR';
model.RangeOfMotion{26}.Dof{1}.Name='rx';
model.RangeOfMotion{26}.Dof{1}.RoM='-Inf Inf';
model.RangeOfMotion{26}.Dof{2}.Name='ry';
model.RangeOfMotion{26}.Dof{2}.RoM='-Inf Inf';
model.RangeOfMotion{26}.Dof{3}.Name='rz';
model.RangeOfMotion{26}.Dof{3}.RoM='-Inf Inf';

model.RangeOfMotion{27}.Name='GKNR';
model.RangeOfMotion{27}.Dof{1}.Name='rx';
model.RangeOfMotion{27}.Dof{1}.RoM='-Inf Inf';
model.RangeOfMotion{27}.Dof{2}.Name='ry';
model.RangeOfMotion{27}.Dof{2}.RoM='-Inf Inf';
model.RangeOfMotion{27}.Dof{3}.Name='rz';
model.RangeOfMotion{27}.Dof{3}.RoM='-Inf Inf';

model.RangeOfMotion{28}.Name='GSPR';
model.RangeOfMotion{28}.Dof{1}.Name='rx';
model.RangeOfMotion{28}.Dof{1}.RoM='-Inf Inf';
model.RangeOfMotion{28}.Dof{2}.Name='ry';
model.RangeOfMotion{28}.Dof{2}.RoM='-Inf Inf';
model.RangeOfMotion{28}.Dof{3}.Name='rz';
model.RangeOfMotion{28}.Dof{3}.RoM='-Inf Inf';

% left leg
model.RangeOfMotion{29}.Name='GHUL';
model.RangeOfMotion{29}.Dof{1}.Name='rx';
model.RangeOfMotion{29}.Dof{1}.RoM='-Inf Inf';
model.RangeOfMotion{29}.Dof{2}.Name='ry';
model.RangeOfMotion{29}.Dof{2}.RoM='-Inf Inf';
model.RangeOfMotion{29}.Dof{3}.Name='rz';
model.RangeOfMotion{29}.Dof{3}.RoM='-Inf Inf';

model.RangeOfMotion{30}.Name='GKNL';
model.RangeOfMotion{30}.Dof{1}.Name='rx';
model.RangeOfMotion{30}.Dof{1}.RoM='-Inf Inf';
model.RangeOfMotion{30}.Dof{2}.Name='ry';
model.RangeOfMotion{30}.Dof{2}.RoM='-Inf Inf';
model.RangeOfMotion{30}.Dof{3}.Name='rz';
model.RangeOfMotion{30}.Dof{3}.RoM='-Inf Inf';

model.RangeOfMotion{31}.Name='GSPL';
model.RangeOfMotion{31}.Dof{1}.Name='rx';
model.RangeOfMotion{31}.Dof{1}.RoM='-Inf Inf';
model.RangeOfMotion{31}.Dof{2}.Name='ry';
model.RangeOfMotion{31}.Dof{2}.RoM='-Inf Inf';
model.RangeOfMotion{31}.Dof{3}.Name='rz';
model.RangeOfMotion{31}.Dof{3}.RoM='-Inf Inf';

%Right clavicle
model.RangeOfMotion{32}.Name='GSBR';
model.RangeOfMotion{32}.Dof{1}.Name='rx';
model.RangeOfMotion{32}.Dof{1}.RoM='-Inf Inf';
model.RangeOfMotion{32}.Dof{2}.Name='ry';
model.RangeOfMotion{32}.Dof{2}.RoM='-Inf Inf';
model.RangeOfMotion{32}.Dof{3}.Name='rz';
model.RangeOfMotion{32}.Dof{3}.RoM='-Inf Inf';

%Right arm
model.RangeOfMotion{33}.Name='GSR';
model.RangeOfMotion{33}.Dof{1}.Name='rx';
model.RangeOfMotion{33}.Dof{1}.RoM='-Inf Inf';
model.RangeOfMotion{33}.Dof{2}.Name='ry';
model.RangeOfMotion{33}.Dof{2}.RoM='-Inf Inf';
model.RangeOfMotion{33}.Dof{3}.Name='rz';
model.RangeOfMotion{33}.Dof{3}.RoM='-Inf Inf';

model.RangeOfMotion{34}.Name='GELR';
model.RangeOfMotion{34}.Dof{1}.Name='rx';
model.RangeOfMotion{34}.Dof{1}.RoM='-Inf Inf';
model.RangeOfMotion{34}.Dof{2}.Name='ry';
model.RangeOfMotion{34}.Dof{2}.RoM='-Inf Inf';
model.RangeOfMotion{34}.Dof{3}.Name='rz';
model.RangeOfMotion{34}.Dof{3}.RoM='-Inf Inf';

model.RangeOfMotion{35}.Name='GHAR';
model.RangeOfMotion{35}.Dof{1}.Name='rx';
model.RangeOfMotion{35}.Dof{1}.RoM='-Inf Inf';
model.RangeOfMotion{35}.Dof{2}.Name='ry';
model.RangeOfMotion{35}.Dof{2}.RoM='-Inf Inf';
model.RangeOfMotion{35}.Dof{3}.Name='rz';
model.RangeOfMotion{35}.Dof{3}.RoM='-Inf Inf';

%left clavicle
model.RangeOfMotion{36}.Name='GSBL';
model.RangeOfMotion{36}.Dof{1}.Name='rx';
model.RangeOfMotion{36}.Dof{1}.RoM='-Inf Inf';
model.RangeOfMotion{36}.Dof{2}.Name='ry';
model.RangeOfMotion{36}.Dof{2}.RoM='-Inf Inf';
model.RangeOfMotion{36}.Dof{3}.Name='rz';
model.RangeOfMotion{36}.Dof{3}.RoM='-Inf Inf';

%Left arm
model.RangeOfMotion{37}.Name='GSL';
model.RangeOfMotion{37}.Dof{1}.Name='rx';
model.RangeOfMotion{37}.Dof{1}.RoM='-Inf Inf';
model.RangeOfMotion{37}.Dof{2}.Name='ry';
model.RangeOfMotion{37}.Dof{2}.RoM='-Inf Inf';
model.RangeOfMotion{37}.Dof{3}.Name='rz';
model.RangeOfMotion{37}.Dof{3}.RoM='-Inf Inf';

model.RangeOfMotion{38}.Name='GELL';
model.RangeOfMotion{38}.Dof{1}.Name='rx';
model.RangeOfMotion{38}.Dof{1}.RoM='-Inf Inf';
model.RangeOfMotion{38}.Dof{2}.Name='ry';
model.RangeOfMotion{38}.Dof{2}.RoM='-Inf Inf';
model.RangeOfMotion{38}.Dof{3}.Name='rz';
model.RangeOfMotion{38}.Dof{3}.RoM='-Inf Inf';

model.RangeOfMotion{39}.Name='GHAL';
model.RangeOfMotion{39}.Dof{1}.Name='rx';
model.RangeOfMotion{39}.Dof{1}.RoM='-Inf Inf';
model.RangeOfMotion{39}.Dof{2}.Name='ry';
model.RangeOfMotion{39}.Dof{2}.RoM='-Inf Inf';
model.RangeOfMotion{39}.Dof{3}.Name='rz';
model.RangeOfMotion{39}.Dof{3}.RoM='-Inf Inf';

model.remarkable='';

model.chains{1}.ChainName='Pelvis';
model.chains{1}.DeltaTetaStop='1';
model.chains{1}.Articulation.Name='GHZ','';
model.chains{1}.Articulation.Dof{1}.Name='x';
model.chains{1}.Articulation.Dof{1}.Weight='1';
model.chains{1}.Articulation.Dof{1}.RefPosture='1';
model.chains{1}.Articulation.Dof{2}.Name='y';
model.chains{1}.Articulation.Dof{2}.Weight='1';
model.chains{1}.Articulation.Dof{2}.RefPosture='1';
model.chains{1}.Articulation.Dof{3}.Name='z';
model.chains{1}.Articulation.Dof{3}.Weight='1';
model.chains{1}.Articulation.Dof{3}.RefPosture='1';
model.chains{1}.Articulation.Dof{4}.Name='rx';
model.chains{1}.Articulation.Dof{4}.Weight='1';
model.chains{1}.Articulation.Dof{4}.RefPosture='1';
model.chains{1}.Articulation.Dof{5}.Name='ry';
model.chains{1}.Articulation.Dof{5}.Weight='1';
model.chains{1}.Articulation.Dof{5}.RefPosture='1';
model.chains{1}.Articulation.Dof{6}.Name='rz';
model.chains{1}.Articulation.Dof{6}.Weight='1';
model.chains{1}.Articulation.Dof{6}.RefPosture='1';
model.chains{1}.Body.ShortBodyName='BEC';
model.chains{1}.Body.Name='pelvis';

model.chains{2}.ChainName='Left Leg';
model.chains{2}.DeltaTetaStop='1';
model.chains{2}.Articulation{1}.Name='GHUL','';
model.chains{2}.Articulation{1}.Dof{1}.Name='rx';
model.chains{2}.Articulation{1}.Dof{1}.Weight='1';
model.chains{2}.Articulation{1}.Dof{1}.RefPosture='1';
model.chains{2}.Articulation{1}.Dof{2}.Name='ry';
model.chains{2}.Articulation{1}.Dof{2}.Weight='1';
model.chains{2}.Articulation{1}.Dof{2}.RefPosture='1';
model.chains{2}.Articulation{1}.Dof{3}.Name='rz';
model.chains{2}.Articulation{1}.Dof{3}.Weight='1';
model.chains{2}.Articulation{1}.Dof{3}.RefPosture='1';

model.chains{2}.Articulation{2}.Name='GKNL','';
model.chains{2}.Articulation{2}.Dof{1}.Name='rx';
model.chains{2}.Articulation{2}.Dof{1}.Weight='1';
model.chains{2}.Articulation{2}.Dof{1}.RefPosture='1';
model.chains{2}.Articulation{2}.Dof{2}.Name='ry';
model.chains{2}.Articulation{2}.Dof{2}.Weight='1';
model.chains{2}.Articulation{2}.Dof{2}.RefPosture='1';
model.chains{2}.Articulation{2}.Dof{3}.Name='rz';
model.chains{2}.Articulation{2}.Dof{3}.Weight='1';
model.chains{2}.Articulation{2}.Dof{3}.RefPosture='1';

model.chains{2}.Articulation{3}.Name='GSPL','';
model.chains{2}.Articulation{3}.Dof{1}.Name='rx';
model.chains{2}.Articulation{3}.Dof{1}.Weight='1';
model.chains{2}.Articulation{3}.Dof{1}.RefPosture='1';
model.chains{2}.Articulation{3}.Dof{2}.Name='ry';
model.chains{2}.Articulation{3}.Dof{2}.Weight='1';
model.chains{2}.Articulation{3}.Dof{2}.RefPosture='1';
model.chains{2}.Articulation{3}.Dof{3}.Name='rz';
model.chains{2}.Articulation{3}.Dof{3}.Weight='1';
model.chains{2}.Articulation{3}.Dof{3}.RefPosture='1';

model.chains{2}.Body{1}.ShortBodyName='OSL';
model.chains{2}.Body{1}.Name='left thigh';
model.chains{2}.Body{2}.ShortBodyName='USL';
model.chains{2}.Body{2}.Name='left lower leg';
model.chains{2}.Body{3}.ShortBodyName='FUL';
model.chains{2}.Body{3}.Name='left foot';

model.chains{3}.ChainName='Right Leg';
model.chains{3}.DeltaTetaStop='1';
model.chains{3}.Articulation{1}.Name='GHUR','';
model.chains{3}.Articulation{1}.Dof{1}.Name='rx';
model.chains{3}.Articulation{1}.Dof{1}.Weight='1';
model.chains{3}.Articulation{1}.Dof{1}.RefPosture='1';
model.chains{3}.Articulation{1}.Dof{2}.Name='ry';
model.chains{3}.Articulation{1}.Dof{2}.Weight='1';
model.chains{3}.Articulation{1}.Dof{2}.RefPosture='1';
model.chains{3}.Articulation{1}.Dof{3}.Name='rz';
model.chains{3}.Articulation{1}.Dof{3}.Weight='1';
model.chains{3}.Articulation{1}.Dof{3}.RefPosture='1';

model.chains{3}.Articulation{2}.Name='GKNR','';
model.chains{3}.Articulation{2}.Dof{1}.Name='rx';
model.chains{3}.Articulation{2}.Dof{1}.Weight='1';
model.chains{3}.Articulation{2}.Dof{1}.RefPosture='1';
model.chains{3}.Articulation{2}.Dof{2}.Name='ry';
model.chains{3}.Articulation{2}.Dof{2}.Weight='1';
model.chains{3}.Articulation{2}.Dof{2}.RefPosture='1';
model.chains{3}.Articulation{2}.Dof{3}.Name='rz';
model.chains{3}.Articulation{2}.Dof{3}.Weight='1';
model.chains{3}.Articulation{2}.Dof{3}.RefPosture='1';

model.chains{3}.Articulation{3}.Name='GSPR','';
model.chains{3}.Articulation{3}.Dof{1}.Name='rx';
model.chains{3}.Articulation{3}.Dof{1}.Weight='1';
model.chains{3}.Articulation{3}.Dof{1}.RefPosture='1';
model.chains{3}.Articulation{3}.Dof{2}.Name='ry';
model.chains{3}.Articulation{3}.Dof{2}.Weight='1';
model.chains{3}.Articulation{3}.Dof{2}.RefPosture='1';
model.chains{3}.Articulation{3}.Dof{3}.Name='rz';
model.chains{3}.Articulation{3}.Dof{3}.Weight='1';
model.chains{3}.Articulation{3}.Dof{3}.RefPosture='1';

model.chains{3}.Body{1}.ShortBodyName='OSR';
model.chains{3}.Body{1}.Name='right thigh';
model.chains{3}.Body{2}.ShortBodyName='USR';
model.chains{3}.Body{2}.Name='right lower leg';
model.chains{3}.Body{3}.ShortBodyName='FUR';
model.chains{3}.Body{3}.Name='right foot';


file=[RepModel 'piper_model_test.xml'];
saveXml(model,file);


%------------------------------------------------------------------------------------------------------
% model.Version=2;
% model.Chains{1}.ChainName='Whole Body';
% model.Chains{1}.DeltaTetaStop=1;
% model.Chains{1}.Articulation{1}.Name='GHZ';
% model.Chains{1}.Articulation{1}.Dof{1}.Name='x';
% model.Chains{1}.Articulation{1}.Dof{1}.Weight=1;
% model.Chains{1}.Articulation{1}.Dof{1}.RefPosture='1';
% model.Chains{1}.Articulation{1}.Dof{2}.Name='y';
% model.Chains{1}.Articulation{1}.Dof{2}.Weight='1';
% model.Chains{1}.Articulation{1}.Dof{2}.RefPosture='1';
% model.Chains{1}.Articulation{1}.Dof{3}.Name='z';
% model.Chains{1}.Articulation{1}.Dof{3}.Weight='1';
% model.Chains{1}.Articulation{1}.Dof{3}.RefPosture='1';
% model.Chains{1}.Articulation{1}.Dof{4}.Name='rx';
% model.Chains{1}.Articulation{1}.Dof{4}.Weight='1';
% model.Chains{1}.Articulation{1}.Dof{4}.RefPosture='1';
% model.Chains{1}.Articulation{1}.Dof{5}.Name='ry';
% model.Chains{1}.Articulation{1}.Dof{5}.Weight='1';
% model.Chains{1}.Articulation{1}.Dof{5}.RefPosture='1';
% model.Chains{1}.Articulation{1}.Dof{6}.Name='rz';
% model.Chains{1}.Articulation{1}.Dof{6}.Weight='1';
% model.Chains{1}.Articulation{1}.Dof{6}.RefPosture='1';
% 
% 
% model.DirectKinematics{1}.ChainName='Whole Body';
% model.DirectKinematics{1}.Posture{1}.FrameName='Initial';
% model.DirectKinematics{1}.Posture{1}.PostureName='CCTs635.ScanPosture';
% model.DirectKinematics{1}.Posture{2}.FrameName='Final';
% model.DirectKinematics{1}.Posture{2}.PostureName='CCTs635.ScanPosture';
% 
% 
% model.InverseKinematics{1}.ChainName='Upper Body';
% model.InverseKinematics{1}.Priority.UnitaryDeltaTetaMax=0.5;
% model.InverseKinematics{1}.Priority.Constraint{1}.Name='AC_L';
% model.InverseKinematics{1}.Priority.Constraint{1}.Weight=1;
% model.InverseKinematics{1}.Priority.Constraint{1}.TolError=1;
% model.InverseKinematics{1}.Priority.Constraint{1}.Target.x='';
% model.InverseKinematics{1}.Priority.Constraint{1}.Target.y='';
% model.InverseKinematics{1}.Priority.Constraint{1}.Target.z='';
% 
% model.InverseKinematics{1}.Priority.Constraint{2}.Name='AC_R';
% model.InverseKinematics{1}.Priority.Constraint{2}.Weight=1;
% model.InverseKinematics{1}.Priority.Constraint{2}.TolError=1;
% model.InverseKinematics{1}.Priority.Constraint{2}.Target.x='';
% model.InverseKinematics{1}.Priority.Constraint{2}.Target.y='';
% model.InverseKinematics{1}.Priority.Constraint{2}.Target.z='';
% 
% file=[RepRPx Subject '\' Subject '_test_command_table.xml'];
% saveXml(model,file);





end

