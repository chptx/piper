function CreateMarkerDefinitionXmlFiles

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

model.Version=1;
model.Markers{1}.Name='AC_L'
model.Markers{1}.BodyName='left clavicle'

model.Markers{2}.Name='AC_R'
model.Markers{2}.BodyName='right clavicle'

model.Markers{3}.Name='ASIS_L'
model.Markers{3}.BodyName='pelvis'

model.Markers{4}.Name='ASIS_R'
model.Markers{4}.BodyName='pelvis'

model.Markers{5}.Name='EL_L'
model.Markers{5}.BodyName='left upper arm'

model.Markers{6}.Name='EL_R'
model.Markers{6}.BodyName='right upper arm'

model.Markers{7}.Name='FEL_L'
model.Markers{7}.BodyName='left thigh'

model.Markers{8}.Name='FEL_R'
model.Markers{8}.BodyName='right thigh'

model.Markers{9}.Name='LM_L'
model.Markers{9}.BodyName='left lower leg'

model.Markers{10}.Name='LM_R'
model.Markers{10}.BodyName='right lower leg'

model.Markers{11}.Name='RS_L'
model.Markers{11}.BodyName='left lower arm'

model.Markers{12}.Name='RS_R'
model.Markers{12}.BodyName='right lower arm'

file=[RepRPx Subject '\' Subject '_test_MarkerDefinition.xml'];
saveXml(model,file);