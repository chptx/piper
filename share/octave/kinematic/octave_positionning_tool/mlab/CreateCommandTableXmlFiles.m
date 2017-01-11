function CreateCommandTableXmlFiles
%CreatePiperXmlFiles create all piper model related xml files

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


%------------------------------------------------------------------------------------------------------
model.Version=2;
model.Chains{1}.ChainName='Whole Body';
model.Chains{1}.DeltaTetaStop=1;
model.Chains{1}.Articulation{1}.Name='GHZ';
model.Chains{1}.Articulation{1}.Dof{1}.Name='x';
model.Chains{1}.Articulation{1}.Dof{1}.Weight=1;
model.Chains{1}.Articulation{1}.Dof{1}.RefPosture='1';
model.Chains{1}.Articulation{1}.Dof{2}.Name='y';
model.Chains{1}.Articulation{1}.Dof{2}.Weight='1';
model.Chains{1}.Articulation{1}.Dof{2}.RefPosture='1';
model.Chains{1}.Articulation{1}.Dof{3}.Name='z';
model.Chains{1}.Articulation{1}.Dof{3}.Weight='1';
model.Chains{1}.Articulation{1}.Dof{3}.RefPosture='1';
model.Chains{1}.Articulation{1}.Dof{4}.Name='rx';
model.Chains{1}.Articulation{1}.Dof{4}.Weight='1';
model.Chains{1}.Articulation{1}.Dof{4}.RefPosture='1';
model.Chains{1}.Articulation{1}.Dof{5}.Name='ry';
model.Chains{1}.Articulation{1}.Dof{5}.Weight='1';
model.Chains{1}.Articulation{1}.Dof{5}.RefPosture='1';
model.Chains{1}.Articulation{1}.Dof{6}.Name='rz';
model.Chains{1}.Articulation{1}.Dof{6}.Weight='1';
model.Chains{1}.Articulation{1}.Dof{6}.RefPosture='1';






% model.Chains{1}.Articulation{2}.Name='GLK';
% model.Chains{1}.Articulation{2}.Dof{1}.Name='rx';
% model.Chains{1}.Articulation{2}.Dof{1}.Weight='1';
% model.Chains{1}.Articulation{2}.Dof{1}.RefPosture='1';
% model.Chains{1}.Articulation{2}.Dof{2}.Name='ry';
% model.Chains{1}.Articulation{2}.Dof{2}.Weight='1';
% model.Chains{1}.Articulation{2}.Dof{2}.RefPosture='1';
% model.Chains{1}.Articulation{2}.Dof{3}.Name='rz';
% model.Chains{1}.Articulation{2}.Dof{3}.Weight='1';
% model.Chains{1}.Articulation{2}.Dof{3}.RefPosture='1';
% 
% model.Chains{1}.Articulation{3}.Name='GBL';
% model.Chains{1}.Articulation{3}.Dof{1}.Name='rx';
% model.Chains{1}.Articulation{3}.Dof{1}.Weight='1';
% model.Chains{1}.Articulation{3}.Dof{1}.RefPosture='1';
% model.Chains{1}.Articulation{3}.Dof{2}.Name='ry';
% model.Chains{1}.Articulation{3}.Dof{2}.Weight='1';
% model.Chains{1}.Articulation{3}.Dof{2}.RefPosture='1';
% model.Chains{1}.Articulation{3}.Dof{3}.Name='rz';
% model.Chains{1}.Articulation{3}.Dof{3}.Weight='1';
% model.Chains{1}.Articulation{3}.Dof{3}.RefPosture='1';
% 
% model.Chains{1}.Articulation{4}.Name='GHB';
% model.Chains{1}.Articulation{4}.Dof{1}.Name='rx';
% model.Chains{1}.Articulation{4}.Dof{1}.Weight='1';
% model.Chains{1}.Articulation{4}.Dof{1}.RefPosture='1';
% model.Chains{1}.Articulation{4}.Dof{2}.Name='ry';
% model.Chains{1}.Articulation{4}.Dof{2}.Weight='1';
% model.Chains{1}.Articulation{4}.Dof{2}.RefPosture='1';
% model.Chains{1}.Articulation{4}.Dof{3}.Name='rz';
% model.Chains{1}.Articulation{4}.Dof{3}.Weight='1';
% model.Chains{1}.Articulation{4}.Dof{3}.RefPosture='1';
% 
% 
% model.Chains{1}.Articulation{5}.Name='GKH';
% model.Chains{1}.Articulation{5}.Dof{1}.Name='rx';
% model.Chains{1}.Articulation{5}.Dof{1}.Weight='1';
% model.Chains{1}.Articulation{5}.Dof{1}.RefPosture='1';
% model.Chains{1}.Articulation{5}.Dof{2}.Name='ry';
% model.Chains{1}.Articulation{5}.Dof{2}.Weight='1';
% model.Chains{1}.Articulation{5}.Dof{2}.RefPosture='1';
% model.Chains{1}.Articulation{5}.Dof{3}.Name='rz';
% model.Chains{1}.Articulation{5}.Dof{3}.Weight='1';
% model.Chains{1}.Articulation{5}.Dof{3}.RefPosture='1';


model.Chains{1}.Articulation{6}.Name='GHUR';
model.Chains{1}.Articulation{6}.Dof{1}.Name='rx';
model.Chains{1}.Articulation{6}.Dof{1}.Weight='1';
model.Chains{1}.Articulation{6}.Dof{1}.RefPosture='1';
model.Chains{1}.Articulation{6}.Dof{2}.Name='ry';
model.Chains{1}.Articulation{6}.Dof{2}.Weight='1';
model.Chains{1}.Articulation{6}.Dof{2}.RefPosture='1';
model.Chains{1}.Articulation{6}.Dof{3}.Name='rz';
model.Chains{1}.Articulation{6}.Dof{3}.Weight='1';
model.Chains{1}.Articulation{6}.Dof{3}.RefPosture='1';


model.Chains{1}.Articulation{7}.Name='GKNR';
model.Chains{1}.Articulation{7}.Dof{1}.Name='rx';
model.Chains{1}.Articulation{7}.Dof{1}.Weight='1';
model.Chains{1}.Articulation{7}.Dof{1}.RefPosture='1';
model.Chains{1}.Articulation{7}.Dof{2}.Name='ry';
model.Chains{1}.Articulation{7}.Dof{2}.Weight='1';
model.Chains{1}.Articulation{7}.Dof{2}.RefPosture='1';
model.Chains{1}.Articulation{7}.Dof{3}.Name='rz';
model.Chains{1}.Articulation{7}.Dof{3}.Weight='1';
model.Chains{1}.Articulation{7}.Dof{3}.RefPosture='1';

model.Chains{1}.Articulation{8}.Name='GSPR';
model.Chains{1}.Articulation{8}.Dof{1}.Name='rx';
model.Chains{1}.Articulation{8}.Dof{1}.Weight='1';
model.Chains{1}.Articulation{8}.Dof{1}.RefPosture='1';
model.Chains{1}.Articulation{8}.Dof{2}.Name='ry';
model.Chains{1}.Articulation{8}.Dof{2}.Weight='1';
model.Chains{1}.Articulation{8}.Dof{2}.RefPosture='1';
model.Chains{1}.Articulation{8}.Dof{3}.Name='rz';
model.Chains{1}.Articulation{8}.Dof{3}.Weight='1';
model.Chains{1}.Articulation{8}.Dof{3}.RefPosture='1';




model.Chains{1}.Articulation{9}.Name='GKNL';
model.Chains{1}.Articulation{9}.Dof{1}.Name='rx';
model.Chains{1}.Articulation{9}.Dof{1}.Weight='1';
model.Chains{1}.Articulation{9}.Dof{1}.RefPosture='1';
model.Chains{1}.Articulation{9}.Dof{2}.Name='ry';
model.Chains{1}.Articulation{9}.Dof{2}.Weight='1';
model.Chains{1}.Articulation{9}.Dof{2}.RefPosture='1';
model.Chains{1}.Articulation{9}.Dof{3}.Name='rz';
model.Chains{1}.Articulation{9}.Dof{3}.Weight='1';
model.Chains{1}.Articulation{9}.Dof{3}.RefPosture='1';

model.Chains{1}.Articulation{10}.Name='GSPL';
model.Chains{1}.Articulation{10}.Dof{1}.Name='rx';
model.Chains{1}.Articulation{10}.Dof{1}.Weight='1';
model.Chains{1}.Articulation{10}.Dof{1}.RefPosture='1';
model.Chains{1}.Articulation{10}.Dof{2}.Name='ry';
model.Chains{1}.Articulation{10}.Dof{2}.Weight='1';
model.Chains{1}.Articulation{10}.Dof{2}.RefPosture='1';
model.Chains{1}.Articulation{10}.Dof{3}.Name='rz';
model.Chains{1}.Articulation{10}.Dof{3}.Weight='1';
model.Chains{1}.Articulation{10}.Dof{3}.RefPosture='1';

model.Chains{1}.Articulation{11}.Name='GSBR';
model.Chains{1}.Articulation{11}.Dof{1}.Name='rx';
model.Chains{1}.Articulation{11}.Dof{1}.Weight='1';
model.Chains{1}.Articulation{11}.Dof{1}.RefPosture='1';
model.Chains{1}.Articulation{11}.Dof{2}.Name='ry';
model.Chains{1}.Articulation{11}.Dof{2}.Weight='1';
model.Chains{1}.Articulation{11}.Dof{2}.RefPosture='1';
model.Chains{1}.Articulation{11}.Dof{3}.Name='rz';
model.Chains{1}.Articulation{11}.Dof{3}.Weight='1';
model.Chains{1}.Articulation{11}.Dof{3}.RefPosture='1';

model.Chains{1}.Articulation{12}.Name='GSR';
model.Chains{1}.Articulation{12}.Dof{1}.Name='rx';
model.Chains{1}.Articulation{12}.Dof{1}.Weight='1';
model.Chains{1}.Articulation{12}.Dof{1}.RefPosture='1';
model.Chains{1}.Articulation{12}.Dof{2}.Name='ry';
model.Chains{1}.Articulation{12}.Dof{2}.Weight='1';
model.Chains{1}.Articulation{12}.Dof{2}.RefPosture='1';
model.Chains{1}.Articulation{12}.Dof{3}.Name='rz';
model.Chains{1}.Articulation{12}.Dof{3}.Weight='1';
model.Chains{1}.Articulation{12}.Dof{3}.RefPosture='1';

model.Chains{1}.Articulation{13}.Name='GELR';
model.Chains{1}.Articulation{13}.Dof{1}.Name='rx';
model.Chains{1}.Articulation{13}.Dof{1}.Weight='1';
model.Chains{1}.Articulation{13}.Dof{1}.RefPosture='1';
model.Chains{1}.Articulation{13}.Dof{2}.Name='ry';
model.Chains{1}.Articulation{13}.Dof{2}.Weight='1';
model.Chains{1}.Articulation{13}.Dof{2}.RefPosture='1';
model.Chains{1}.Articulation{13}.Dof{3}.Name='rz';
model.Chains{1}.Articulation{13}.Dof{3}.Weight='1';
model.Chains{1}.Articulation{13}.Dof{3}.RefPosture='1';


model.Chains{1}.Articulation{14}.Name='GHAR';
model.Chains{1}.Articulation{14}.Dof{1}.Name='rx';
model.Chains{1}.Articulation{14}.Dof{1}.Weight='1';
model.Chains{1}.Articulation{14}.Dof{1}.RefPosture='1';
model.Chains{1}.Articulation{14}.Dof{2}.Name='ry';
model.Chains{1}.Articulation{14}.Dof{2}.Weight='1';
model.Chains{1}.Articulation{14}.Dof{2}.RefPosture='1';
model.Chains{1}.Articulation{14}.Dof{3}.Name='rz';
model.Chains{1}.Articulation{14}.Dof{3}.Weight='1';
model.Chains{1}.Articulation{14}.Dof{3}.RefPosture='1';

model.Chains{1}.Articulation{15}.Name='GSBL';
model.Chains{1}.Articulation{15}.Dof{1}.Name='rx';
model.Chains{1}.Articulation{15}.Dof{1}.Weight='1';
model.Chains{1}.Articulation{15}.Dof{1}.RefPosture='1';
model.Chains{1}.Articulation{15}.Dof{2}.Name='ry';
model.Chains{1}.Articulation{15}.Dof{2}.Weight='1';
model.Chains{1}.Articulation{15}.Dof{2}.RefPosture='1';
model.Chains{1}.Articulation{15}.Dof{3}.Name='rz';
model.Chains{1}.Articulation{15}.Dof{3}.Weight='1';
model.Chains{1}.Articulation{15}.Dof{3}.RefPosture='1';

model.Chains{1}.Articulation{16}.Name='GSL';
model.Chains{1}.Articulation{16}.Dof{1}.Name='rx';
model.Chains{1}.Articulation{16}.Dof{1}.Weight='1';
model.Chains{1}.Articulation{16}.Dof{1}.RefPosture='1';
model.Chains{1}.Articulation{16}.Dof{2}.Name='ry';
model.Chains{1}.Articulation{16}.Dof{2}.Weight='1';
model.Chains{1}.Articulation{16}.Dof{2}.RefPosture='1';
model.Chains{1}.Articulation{16}.Dof{3}.Name='rz';
model.Chains{1}.Articulation{16}.Dof{3}.Weight='1';
model.Chains{1}.Articulation{16}.Dof{3}.RefPosture='1';

model.Chains{1}.Articulation{17}.Name='GELL';
model.Chains{1}.Articulation{17}.Dof{1}.Name='rx';
model.Chains{1}.Articulation{17}.Dof{1}.Weight='1';
model.Chains{1}.Articulation{17}.Dof{1}.RefPosture='1';
model.Chains{1}.Articulation{17}.Dof{2}.Name='ry';
model.Chains{1}.Articulation{17}.Dof{2}.Weight='1';
model.Chains{1}.Articulation{17}.Dof{2}.RefPosture='1';
model.Chains{1}.Articulation{17}.Dof{3}.Name='rz';
model.Chains{1}.Articulation{17}.Dof{3}.Weight='1';
model.Chains{1}.Articulation{17}.Dof{3}.RefPosture='1';

model.Chains{1}.Articulation{18}.Name='GHAL';
model.Chains{1}.Articulation{18}.Dof{1}.Name='rx';
model.Chains{1}.Articulation{18}.Dof{1}.Weight='1';
model.Chains{1}.Articulation{18}.Dof{1}.RefPosture='1';
model.Chains{1}.Articulation{18}.Dof{2}.Name='ry';
model.Chains{1}.Articulation{18}.Dof{2}.Weight='1';
model.Chains{1}.Articulation{18}.Dof{2}.RefPosture='1';
model.Chains{1}.Articulation{18}.Dof{3}.Name='rz';
model.Chains{1}.Articulation{18}.Dof{3}.Weight='1';
model.Chains{1}.Articulation{18}.Dof{3}.RefPosture='1';




model.Chains{1}.Articulation{19}.Name='L5';
model.Chains{1}.Articulation{19}.Dof{1}.Name='rx';
model.Chains{1}.Articulation{19}.Dof{1}.Weight='1';
model.Chains{1}.Articulation{19}.Dof{1}.RefPosture='1';
model.Chains{1}.Articulation{19}.Dof{2}.Name='ry';
model.Chains{1}.Articulation{19}.Dof{2}.Weight='1';
model.Chains{1}.Articulation{19}.Dof{2}.RefPosture='1';
model.Chains{1}.Articulation{19}.Dof{3}.Name='rz';
model.Chains{1}.Articulation{19}.Dof{3}.Weight='1';
model.Chains{1}.Articulation{19}.Dof{3}.RefPosture='1';

model.Chains{1}.Articulation{20}.Name='L4';
model.Chains{1}.Articulation{20}.Dof{1}.Name='rx';
model.Chains{1}.Articulation{20}.Dof{1}.Weight='1';
model.Chains{1}.Articulation{20}.Dof{1}.RefPosture='1';
model.Chains{1}.Articulation{20}.Dof{2}.Name='ry';
model.Chains{1}.Articulation{20}.Dof{2}.Weight='1';
model.Chains{1}.Articulation{20}.Dof{2}.RefPosture='1';
model.Chains{1}.Articulation{20}.Dof{3}.Name='rz';
model.Chains{1}.Articulation{20}.Dof{3}.Weight='1';
model.Chains{1}.Articulation{20}.Dof{3}.RefPosture='1';

model.Chains{1}.Articulation{21}.Name='L3';
model.Chains{1}.Articulation{21}.Dof{1}.Name='rx';
model.Chains{1}.Articulation{21}.Dof{1}.Weight='1';
model.Chains{1}.Articulation{21}.Dof{1}.RefPosture='1';
model.Chains{1}.Articulation{21}.Dof{2}.Name='ry';
model.Chains{1}.Articulation{21}.Dof{2}.Weight='1';
model.Chains{1}.Articulation{21}.Dof{2}.RefPosture='1';
model.Chains{1}.Articulation{21}.Dof{3}.Name='rz';
model.Chains{1}.Articulation{21}.Dof{3}.Weight='1';
model.Chains{1}.Articulation{21}.Dof{3}.RefPosture='1';

model.Chains{1}.Articulation{22}.Name='L2';
model.Chains{1}.Articulation{22}.Dof{1}.Name='rx';
model.Chains{1}.Articulation{22}.Dof{1}.Weight='1';
model.Chains{1}.Articulation{22}.Dof{1}.RefPosture='1';
model.Chains{1}.Articulation{22}.Dof{2}.Name='ry';
model.Chains{1}.Articulation{22}.Dof{2}.Weight='1';
model.Chains{1}.Articulation{22}.Dof{2}.RefPosture='1';
model.Chains{1}.Articulation{22}.Dof{3}.Name='rz';
model.Chains{1}.Articulation{22}.Dof{3}.Weight='1';
model.Chains{1}.Articulation{22}.Dof{3}.RefPosture='1';

model.Chains{1}.Articulation{23}.Name='L1';
model.Chains{1}.Articulation{23}.Dof{1}.Name='rx';
model.Chains{1}.Articulation{23}.Dof{1}.Weight='1';
model.Chains{1}.Articulation{23}.Dof{1}.RefPosture='1';
model.Chains{1}.Articulation{23}.Dof{2}.Name='ry';
model.Chains{1}.Articulation{23}.Dof{2}.Weight='1';
model.Chains{1}.Articulation{23}.Dof{2}.RefPosture='1';
model.Chains{1}.Articulation{23}.Dof{3}.Name='rz';
model.Chains{1}.Articulation{23}.Dof{3}.Weight='1';
model.Chains{1}.Articulation{23}.Dof{3}.RefPosture='1';


model.Chains{1}.Articulation{24}.Name='T12';
model.Chains{1}.Articulation{24}.Dof{1}.Name='rx';
model.Chains{1}.Articulation{24}.Dof{1}.Weight='1';
model.Chains{1}.Articulation{24}.Dof{1}.RefPosture='1';
model.Chains{1}.Articulation{24}.Dof{2}.Name='ry';
model.Chains{1}.Articulation{24}.Dof{2}.Weight='1';
model.Chains{1}.Articulation{24}.Dof{2}.RefPosture='1';
model.Chains{1}.Articulation{24}.Dof{3}.Name='rz';
model.Chains{1}.Articulation{24}.Dof{3}.Weight='1';
model.Chains{1}.Articulation{24}.Dof{3}.RefPosture='1';

model.Chains{1}.Articulation{25}.Name='T11';
model.Chains{1}.Articulation{25}.Dof{1}.Name='rx';
model.Chains{1}.Articulation{25}.Dof{1}.Weight='1';
model.Chains{1}.Articulation{25}.Dof{1}.RefPosture='1';
model.Chains{1}.Articulation{25}.Dof{2}.Name='ry';
model.Chains{1}.Articulation{25}.Dof{2}.Weight='1';
model.Chains{1}.Articulation{25}.Dof{2}.RefPosture='1';
model.Chains{1}.Articulation{25}.Dof{3}.Name='rz';
model.Chains{1}.Articulation{25}.Dof{3}.Weight='1';
model.Chains{1}.Articulation{25}.Dof{3}.RefPosture='1';

model.Chains{1}.Articulation{26}.Name='T10';
model.Chains{1}.Articulation{26}.Dof{1}.Name='rx';
model.Chains{1}.Articulation{26}.Dof{1}.Weight='1';
model.Chains{1}.Articulation{26}.Dof{1}.RefPosture='1';
model.Chains{1}.Articulation{26}.Dof{2}.Name='ry';
model.Chains{1}.Articulation{26}.Dof{2}.Weight='1';
model.Chains{1}.Articulation{26}.Dof{2}.RefPosture='1';
model.Chains{1}.Articulation{26}.Dof{3}.Name='rz';
model.Chains{1}.Articulation{26}.Dof{3}.Weight='1';
model.Chains{1}.Articulation{26}.Dof{3}.RefPosture='1';


model.Chains{1}.Articulation{27}.Name='T09';
model.Chains{1}.Articulation{27}.Dof{1}.Name='rx';
model.Chains{1}.Articulation{27}.Dof{1}.Weight='1';
model.Chains{1}.Articulation{27}.Dof{1}.RefPosture='1';
model.Chains{1}.Articulation{27}.Dof{2}.Name='ry';
model.Chains{1}.Articulation{27}.Dof{2}.Weight='1';
model.Chains{1}.Articulation{27}.Dof{2}.RefPosture='1';
model.Chains{1}.Articulation{27}.Dof{3}.Name='rz';
model.Chains{1}.Articulation{27}.Dof{3}.Weight='1';
model.Chains{1}.Articulation{27}.Dof{3}.RefPosture='1';

model.Chains{1}.Articulation{28}.Name='T08';
model.Chains{1}.Articulation{28}.Dof{1}.Name='rx';
model.Chains{1}.Articulation{28}.Dof{1}.Weight='1';
model.Chains{1}.Articulation{28}.Dof{1}.RefPosture='1';
model.Chains{1}.Articulation{28}.Dof{2}.Name='ry';
model.Chains{1}.Articulation{28}.Dof{2}.Weight='1';
model.Chains{1}.Articulation{28}.Dof{2}.RefPosture='1';
model.Chains{1}.Articulation{28}.Dof{3}.Name='rz';
model.Chains{1}.Articulation{28}.Dof{3}.Weight='1';
model.Chains{1}.Articulation{28}.Dof{3}.RefPosture='1';

model.Chains{1}.Articulation{29}.Name='T07';
model.Chains{1}.Articulation{29}.Dof{1}.Name='rx';
model.Chains{1}.Articulation{29}.Dof{1}.Weight='1';
model.Chains{1}.Articulation{29}.Dof{1}.RefPosture='1';
model.Chains{1}.Articulation{29}.Dof{2}.Name='ry';
model.Chains{1}.Articulation{29}.Dof{2}.Weight='1';
model.Chains{1}.Articulation{29}.Dof{2}.RefPosture='1';
model.Chains{1}.Articulation{29}.Dof{3}.Name='rz';
model.Chains{1}.Articulation{29}.Dof{3}.Weight='1';
model.Chains{1}.Articulation{29}.Dof{3}.RefPosture='1';


model.Chains{1}.Articulation{30}.Name='T06';
model.Chains{1}.Articulation{30}.Dof{1}.Name='rx';
model.Chains{1}.Articulation{30}.Dof{1}.Weight='1';
model.Chains{1}.Articulation{30}.Dof{1}.RefPosture='1';
model.Chains{1}.Articulation{30}.Dof{2}.Name='ry';
model.Chains{1}.Articulation{30}.Dof{2}.Weight='1';
model.Chains{1}.Articulation{30}.Dof{2}.RefPosture='1';
model.Chains{1}.Articulation{30}.Dof{3}.Name='rz';
model.Chains{1}.Articulation{30}.Dof{3}.Weight='1';
model.Chains{1}.Articulation{30}.Dof{3}.RefPosture='1';

model.Chains{1}.Articulation{31}.Name='T05';
model.Chains{1}.Articulation{31}.Dof{1}.Name='rx';
model.Chains{1}.Articulation{31}.Dof{1}.Weight='1';
model.Chains{1}.Articulation{31}.Dof{1}.RefPosture='1';
model.Chains{1}.Articulation{31}.Dof{2}.Name='ry';
model.Chains{1}.Articulation{31}.Dof{2}.Weight='1';
model.Chains{1}.Articulation{31}.Dof{2}.RefPosture='1';
model.Chains{1}.Articulation{31}.Dof{3}.Name='rz';
model.Chains{1}.Articulation{31}.Dof{3}.Weight='1';
model.Chains{1}.Articulation{31}.Dof{3}.RefPosture='1';

model.Chains{1}.Articulation{32}.Name='T04';
model.Chains{1}.Articulation{32}.Dof{1}.Name='rx';
model.Chains{1}.Articulation{32}.Dof{1}.Weight='1';
model.Chains{1}.Articulation{32}.Dof{1}.RefPosture='1';
model.Chains{1}.Articulation{32}.Dof{2}.Name='ry';
model.Chains{1}.Articulation{32}.Dof{2}.Weight='1';
model.Chains{1}.Articulation{32}.Dof{2}.RefPosture='1';
model.Chains{1}.Articulation{32}.Dof{3}.Name='rz';
model.Chains{1}.Articulation{32}.Dof{3}.Weight='1';
model.Chains{1}.Articulation{32}.Dof{3}.RefPosture='1';




model.Chains{1}.Articulation{33}.Name='C7';
model.Chains{1}.Articulation{33}.Dof{1}.Name='rx';
model.Chains{1}.Articulation{33}.Dof{1}.Weight='1';
model.Chains{1}.Articulation{33}.Dof{1}.RefPosture='1';
model.Chains{1}.Articulation{33}.Dof{2}.Name='ry';
model.Chains{1}.Articulation{33}.Dof{2}.Weight='1';
model.Chains{1}.Articulation{33}.Dof{2}.RefPosture='1';
model.Chains{1}.Articulation{33}.Dof{3}.Name='rz';
model.Chains{1}.Articulation{33}.Dof{3}.Weight='1';
model.Chains{1}.Articulation{33}.Dof{3}.RefPosture='1';

model.Chains{1}.Articulation{34}.Name='C6';
model.Chains{1}.Articulation{34}.Dof{1}.Name='rx';
model.Chains{1}.Articulation{34}.Dof{1}.Weight='1';
model.Chains{1}.Articulation{34}.Dof{1}.RefPosture='1';
model.Chains{1}.Articulation{34}.Dof{2}.Name='ry';
model.Chains{1}.Articulation{34}.Dof{2}.Weight='1';
model.Chains{1}.Articulation{34}.Dof{2}.RefPosture='1';
model.Chains{1}.Articulation{34}.Dof{3}.Name='rz';
model.Chains{1}.Articulation{34}.Dof{3}.Weight='1';
model.Chains{1}.Articulation{34}.Dof{3}.RefPosture='1';

model.Chains{1}.Articulation{35}.Name='C5';
model.Chains{1}.Articulation{35}.Dof{1}.Name='rx';
model.Chains{1}.Articulation{35}.Dof{1}.Weight='1';
model.Chains{1}.Articulation{35}.Dof{1}.RefPosture='1';
model.Chains{1}.Articulation{35}.Dof{2}.Name='ry';
model.Chains{1}.Articulation{35}.Dof{2}.Weight='1';
model.Chains{1}.Articulation{35}.Dof{2}.RefPosture='1';
model.Chains{1}.Articulation{35}.Dof{3}.Name='rz';
model.Chains{1}.Articulation{35}.Dof{3}.Weight='1';
model.Chains{1}.Articulation{35}.Dof{3}.RefPosture='1';

model.Chains{1}.Articulation{36}.Name='C4';
model.Chains{1}.Articulation{36}.Dof{1}.Name='rx';
model.Chains{1}.Articulation{36}.Dof{1}.Weight='1';
model.Chains{1}.Articulation{36}.Dof{1}.RefPosture='1';
model.Chains{1}.Articulation{36}.Dof{2}.Name='ry';
model.Chains{1}.Articulation{36}.Dof{2}.Weight='1';
model.Chains{1}.Articulation{36}.Dof{2}.RefPosture='1';
model.Chains{1}.Articulation{36}.Dof{3}.Name='rz';
model.Chains{1}.Articulation{36}.Dof{3}.Weight='1';
model.Chains{1}.Articulation{36}.Dof{3}.RefPosture='1';

model.Chains{1}.Articulation{37}.Name='C3';
model.Chains{1}.Articulation{37}.Dof{1}.Name='rx';
model.Chains{1}.Articulation{37}.Dof{1}.Weight='1';
model.Chains{1}.Articulation{37}.Dof{1}.RefPosture='1';
model.Chains{1}.Articulation{37}.Dof{2}.Name='ry';
model.Chains{1}.Articulation{37}.Dof{2}.Weight='1';
model.Chains{1}.Articulation{37}.Dof{2}.RefPosture='1';
model.Chains{1}.Articulation{37}.Dof{3}.Name='rz';
model.Chains{1}.Articulation{37}.Dof{3}.Weight='1';
model.Chains{1}.Articulation{37}.Dof{3}.RefPosture='1';

model.Chains{1}.Articulation{38}.Name='C2';
model.Chains{1}.Articulation{38}.Dof{1}.Name='rx';
model.Chains{1}.Articulation{38}.Dof{1}.Weight='1';
model.Chains{1}.Articulation{38}.Dof{1}.RefPosture='1';
model.Chains{1}.Articulation{38}.Dof{2}.Name='ry';
model.Chains{1}.Articulation{38}.Dof{2}.Weight='1';
model.Chains{1}.Articulation{38}.Dof{2}.RefPosture='1';
model.Chains{1}.Articulation{38}.Dof{3}.Name='rz';
model.Chains{1}.Articulation{38}.Dof{3}.Weight='1';
model.Chains{1}.Articulation{38}.Dof{3}.RefPosture='1';


model.Chains{1}.Articulation{39}.Name='C1';
model.Chains{1}.Articulation{39}.Dof{1}.Name='rx';
model.Chains{1}.Articulation{39}.Dof{1}.Weight='1';
model.Chains{1}.Articulation{39}.Dof{1}.RefPosture='1';
model.Chains{1}.Articulation{39}.Dof{2}.Name='ry';
model.Chains{1}.Articulation{39}.Dof{2}.Weight='1';
model.Chains{1}.Articulation{39}.Dof{2}.RefPosture='1';
model.Chains{1}.Articulation{39}.Dof{3}.Name='rz';
model.Chains{1}.Articulation{39}.Dof{3}.Weight='1';
model.Chains{1}.Articulation{39}.Dof{3}.RefPosture='1';



model.Chains{1}.Articulation{40}.Name='GHUL';
model.Chains{1}.Articulation{40}.Dof{1}.Name='rx';
model.Chains{1}.Articulation{40}.Dof{1}.Weight='1';
model.Chains{1}.Articulation{40}.Dof{1}.RefPosture='1';
model.Chains{1}.Articulation{40}.Dof{2}.Name='ry';
model.Chains{1}.Articulation{40}.Dof{2}.Weight='1';
model.Chains{1}.Articulation{40}.Dof{2}.RefPosture='1';
model.Chains{1}.Articulation{40}.Dof{3}.Name='rz';
model.Chains{1}.Articulation{40}.Dof{3}.Weight='1';
model.Chains{1}.Articulation{40}.Dof{3}.RefPosture='1';


model.Chains{1}.Articulation{41}.Name='T03';
model.Chains{1}.Articulation{41}.Dof{1}.Name='rx';
model.Chains{1}.Articulation{41}.Dof{1}.Weight='1';
model.Chains{1}.Articulation{41}.Dof{1}.RefPosture='1';
model.Chains{1}.Articulation{41}.Dof{2}.Name='ry';
model.Chains{1}.Articulation{41}.Dof{2}.Weight='1';
model.Chains{1}.Articulation{41}.Dof{2}.RefPosture='1';
model.Chains{1}.Articulation{41}.Dof{3}.Name='rz';
model.Chains{1}.Articulation{41}.Dof{3}.Weight='1';
model.Chains{1}.Articulation{41}.Dof{3}.RefPosture='1';

model.Chains{1}.Articulation{42}.Name='T02';
model.Chains{1}.Articulation{42}.Dof{1}.Name='rx';
model.Chains{1}.Articulation{42}.Dof{1}.Weight='1';
model.Chains{1}.Articulation{42}.Dof{1}.RefPosture='1';
model.Chains{1}.Articulation{42}.Dof{2}.Name='ry';
model.Chains{1}.Articulation{42}.Dof{2}.Weight='1';
model.Chains{1}.Articulation{42}.Dof{2}.RefPosture='1';
model.Chains{1}.Articulation{42}.Dof{3}.Name='rz';
model.Chains{1}.Articulation{42}.Dof{3}.Weight='1';
model.Chains{1}.Articulation{42}.Dof{3}.RefPosture='1';

model.Chains{1}.Articulation{43}.Name='T01';
model.Chains{1}.Articulation{43}.Dof{1}.Name='rx';
model.Chains{1}.Articulation{43}.Dof{1}.Weight='1';
model.Chains{1}.Articulation{43}.Dof{1}.RefPosture='1';
model.Chains{1}.Articulation{43}.Dof{2}.Name='ry';
model.Chains{1}.Articulation{43}.Dof{2}.Weight='1';
model.Chains{1}.Articulation{43}.Dof{2}.RefPosture='1';
model.Chains{1}.Articulation{43}.Dof{3}.Name='rz';
model.Chains{1}.Articulation{43}.Dof{3}.Weight='1';
model.Chains{1}.Articulation{43}.Dof{3}.RefPosture='1';


model.Chains{2}.ChainName='Upper Body';
model.Chains{2}.DeltaTetaStop=1;
%%%%%---------Piper with spine 3 joints---------
% model.Chains{2}.Articulation{1}.Name='GLK';
% model.Chains{2}.Articulation{1}.Dof{1}.Name='rx';
% model.Chains{2}.Articulation{1}.Dof{1}.Weight='1';
% model.Chains{2}.Articulation{1}.Dof{1}.RefPosture='1';
% model.Chains{2}.Articulation{1}.Dof{2}.Name='ry';
% model.Chains{2}.Articulation{1}.Dof{2}.Weight='1';
% model.Chains{2}.Articulation{1}.Dof{2}.RefPosture='1';
% model.Chains{2}.Articulation{1}.Dof{3}.Name='rz';
% model.Chains{2}.Articulation{1}.Dof{3}.Weight='1';
% model.Chains{2}.Articulation{1}.Dof{3}.RefPosture='1';
% 
% model.Chains{2}.Articulation{2}.Name='GBL';
% model.Chains{2}.Articulation{2}.Dof{1}.Name='rx';
% model.Chains{2}.Articulation{2}.Dof{1}.Weight='1';
% model.Chains{2}.Articulation{2}.Dof{1}.RefPosture='1';
% model.Chains{2}.Articulation{2}.Dof{2}.Name='ry';
% model.Chains{2}.Articulation{2}.Dof{2}.Weight='1';
% model.Chains{2}.Articulation{2}.Dof{2}.RefPosture='1';
% model.Chains{2}.Articulation{2}.Dof{3}.Name='rz';
% model.Chains{2}.Articulation{2}.Dof{3}.Weight='1';
% model.Chains{2}.Articulation{2}.Dof{3}.RefPosture='1';


model.Chains{2}.Articulation{1}.Name='L5';
model.Chains{2}.Articulation{1}.Dof{1}.Name='rx';
model.Chains{2}.Articulation{1}.Dof{1}.Weight='1';
model.Chains{2}.Articulation{1}.Dof{1}.RefPosture='1';
model.Chains{2}.Articulation{1}.Dof{2}.Name='ry';
model.Chains{2}.Articulation{1}.Dof{2}.Weight='1';
model.Chains{2}.Articulation{1}.Dof{2}.RefPosture='1';
model.Chains{2}.Articulation{1}.Dof{3}.Name='rz';
model.Chains{2}.Articulation{1}.Dof{3}.Weight='1';
model.Chains{2}.Articulation{1}.Dof{3}.RefPosture='1';




model.Chains{2}.Articulation{2}.Name='T12';
model.Chains{2}.Articulation{2}.Dof{1}.Name='rx';
model.Chains{2}.Articulation{2}.Dof{1}.Weight='1';
model.Chains{2}.Articulation{2}.Dof{1}.RefPosture='1';
model.Chains{2}.Articulation{2}.Dof{2}.Name='ry';
model.Chains{2}.Articulation{2}.Dof{2}.Weight='1';
model.Chains{2}.Articulation{2}.Dof{2}.RefPosture='1';
model.Chains{2}.Articulation{2}.Dof{3}.Name='rz';
model.Chains{2}.Articulation{2}.Dof{3}.Weight='1';
model.Chains{2}.Articulation{2}.Dof{3}.RefPosture='1';


model.Chains{2}.Articulation{3}.Name='GSR';
model.Chains{2}.Articulation{3}.Dof{1}.Name='rx';
model.Chains{2}.Articulation{3}.Dof{1}.Weight='1';
model.Chains{2}.Articulation{3}.Dof{1}.RefPosture='1';
model.Chains{2}.Articulation{3}.Dof{2}.Name='ry';
model.Chains{2}.Articulation{3}.Dof{2}.Weight='1';
model.Chains{2}.Articulation{3}.Dof{2}.RefPosture='1';
model.Chains{2}.Articulation{3}.Dof{3}.Name='rz';
model.Chains{2}.Articulation{3}.Dof{3}.Weight='1';
model.Chains{2}.Articulation{3}.Dof{3}.RefPosture='1';


model.Chains{2}.Articulation{4}.Name='GELR';
model.Chains{2}.Articulation{4}.Dof{1}.Name='rx';
model.Chains{2}.Articulation{4}.Dof{1}.Weight='1';
model.Chains{2}.Articulation{4}.Dof{1}.RefPosture='1';

model.Chains{2}.Articulation{5}.Name='GSL';
model.Chains{2}.Articulation{5}.Dof{1}.Name='rx';
model.Chains{2}.Articulation{5}.Dof{1}.Weight='1';
model.Chains{2}.Articulation{5}.Dof{1}.RefPosture='1';
model.Chains{2}.Articulation{5}.Dof{2}.Name='ry';
model.Chains{2}.Articulation{5}.Dof{2}.Weight='1';
model.Chains{2}.Articulation{5}.Dof{2}.RefPosture='1';
model.Chains{2}.Articulation{5}.Dof{3}.Name='rz';
model.Chains{2}.Articulation{5}.Dof{3}.Weight='1';
model.Chains{2}.Articulation{5}.Dof{3}.RefPosture='1';


model.Chains{2}.Articulation{6}.Name='GELL';
model.Chains{2}.Articulation{6}.Dof{1}.Name='rx';
model.Chains{2}.Articulation{6}.Dof{1}.Weight='1';
model.Chains{2}.Articulation{6}.Dof{1}.RefPosture='1';

model.Chains{2}.Articulation{7}.Name='L4';
model.Chains{2}.Articulation{7}.Dof{1}.Name='rx';
model.Chains{2}.Articulation{7}.Dof{1}.Weight='1';
model.Chains{2}.Articulation{7}.Dof{1}.RefPosture='1';
model.Chains{2}.Articulation{7}.Dof{2}.Name='ry';
model.Chains{2}.Articulation{7}.Dof{2}.Weight='1';
model.Chains{2}.Articulation{7}.Dof{2}.RefPosture='1';
model.Chains{2}.Articulation{7}.Dof{3}.Name='rz';
model.Chains{2}.Articulation{7}.Dof{3}.Weight='1';
model.Chains{2}.Articulation{7}.Dof{3}.RefPosture='1';

model.Chains{2}.Articulation{8}.Name='L3';
model.Chains{2}.Articulation{8}.Dof{1}.Name='rx';
model.Chains{2}.Articulation{8}.Dof{1}.Weight='1';
model.Chains{2}.Articulation{8}.Dof{1}.RefPosture='1';
model.Chains{2}.Articulation{8}.Dof{2}.Name='ry';
model.Chains{2}.Articulation{8}.Dof{2}.Weight='1';
model.Chains{2}.Articulation{8}.Dof{2}.RefPosture='1';
model.Chains{2}.Articulation{8}.Dof{3}.Name='rz';
model.Chains{2}.Articulation{8}.Dof{3}.Weight='1';
model.Chains{2}.Articulation{8}.Dof{3}.RefPosture='1';

model.Chains{2}.Articulation{9}.Name='L2';
model.Chains{2}.Articulation{9}.Dof{1}.Name='rx';
model.Chains{2}.Articulation{9}.Dof{1}.Weight='1';
model.Chains{2}.Articulation{9}.Dof{1}.RefPosture='1';
model.Chains{2}.Articulation{9}.Dof{2}.Name='ry';
model.Chains{2}.Articulation{9}.Dof{2}.Weight='1';
model.Chains{2}.Articulation{9}.Dof{2}.RefPosture='1';
model.Chains{2}.Articulation{9}.Dof{3}.Name='rz';
model.Chains{2}.Articulation{9}.Dof{3}.Weight='1';
model.Chains{2}.Articulation{9}.Dof{3}.RefPosture='1';

model.Chains{2}.Articulation{10}.Name='L1';
model.Chains{2}.Articulation{10}.Dof{1}.Name='rx';
model.Chains{2}.Articulation{10}.Dof{1}.Weight='1';
model.Chains{2}.Articulation{10}.Dof{1}.RefPosture='1';
model.Chains{2}.Articulation{10}.Dof{2}.Name='ry';
model.Chains{2}.Articulation{10}.Dof{2}.Weight='1';
model.Chains{2}.Articulation{10}.Dof{2}.RefPosture='1';
model.Chains{2}.Articulation{10}.Dof{3}.Name='rz';
model.Chains{2}.Articulation{10}.Dof{3}.Weight='1';
model.Chains{2}.Articulation{10}.Dof{3}.RefPosture='1';

model.Chains{3}.ChainName='Lower Body';
model.Chains{3}.DeltaTetaStop=1;
model.Chains{3}.Articulation{1}.Name='GHUR';
model.Chains{3}.Articulation{1}.Dof{1}.Name='rx';
model.Chains{3}.Articulation{1}.Dof{1}.Weight='1';
model.Chains{3}.Articulation{1}.Dof{1}.RefPosture='1';
model.Chains{3}.Articulation{1}.Dof{2}.Name='ry';
model.Chains{3}.Articulation{1}.Dof{2}.Weight='1';
model.Chains{3}.Articulation{1}.Dof{2}.RefPosture='1';
model.Chains{3}.Articulation{1}.Dof{3}.Name='rz';
model.Chains{3}.Articulation{1}.Dof{3}.Weight='1';
model.Chains{3}.Articulation{1}.Dof{3}.RefPosture='1';

model.Chains{3}.Articulation{2}.Name='GKNR';
model.Chains{3}.Articulation{2}.Dof{1}.Name='rz';
model.Chains{3}.Articulation{2}.Dof{1}.Weight='1';
model.Chains{3}.Articulation{2}.Dof{1}.RefPosture='1';

model.Chains{3}.Articulation{3}.Name='GHUL';
model.Chains{3}.Articulation{3}.Dof{1}.Name='rx';
model.Chains{3}.Articulation{3}.Dof{1}.Weight='1';
model.Chains{3}.Articulation{3}.Dof{1}.RefPosture='1';
model.Chains{3}.Articulation{3}.Dof{2}.Name='ry';
model.Chains{3}.Articulation{3}.Dof{2}.Weight='1';
model.Chains{3}.Articulation{3}.Dof{2}.RefPosture='1';
model.Chains{3}.Articulation{3}.Dof{3}.Name='rz';
model.Chains{3}.Articulation{3}.Dof{3}.Weight='1';
model.Chains{3}.Articulation{3}.Dof{3}.RefPosture='1';

model.Chains{3}.Articulation{4}.Name='GKNL';
model.Chains{3}.Articulation{4}.Dof{1}.Name='rz';
model.Chains{3}.Articulation{4}.Dof{1}.Weight='1';
model.Chains{3}.Articulation{4}.Dof{1}.RefPosture='1';





model.DirectKinematics{1}.ChainName='Whole Body';
model.DirectKinematics{1}.Posture{1}.FrameName='Initial';
model.DirectKinematics{1}.Posture{1}.PostureName='CCTs635.ScanPosture';
model.DirectKinematics{1}.Posture{2}.FrameName='Final';
model.DirectKinematics{1}.Posture{2}.PostureName='CCTs635.ScanPosture';


model.InverseKinematics{1}.ChainName='Upper Body';
model.InverseKinematics{1}.Priority.UnitaryDeltaTetaMax=0.5;
model.InverseKinematics{1}.Priority.Constraint{1}.Name='AC_L';
model.InverseKinematics{1}.Priority.Constraint{1}.Weight=1;
model.InverseKinematics{1}.Priority.Constraint{1}.TolError=1;
model.InverseKinematics{1}.Priority.Constraint{1}.Target.x='';
model.InverseKinematics{1}.Priority.Constraint{1}.Target.y='';
model.InverseKinematics{1}.Priority.Constraint{1}.Target.z='';

model.InverseKinematics{1}.Priority.Constraint{2}.Name='AC_R';
model.InverseKinematics{1}.Priority.Constraint{2}.Weight=1;
model.InverseKinematics{1}.Priority.Constraint{2}.TolError=1;
model.InverseKinematics{1}.Priority.Constraint{2}.Target.x='';
model.InverseKinematics{1}.Priority.Constraint{2}.Target.y='';
model.InverseKinematics{1}.Priority.Constraint{2}.Target.z='';

model.InverseKinematics{1}.Priority.Constraint{3}.Name='ASIS_R';
model.InverseKinematics{1}.Priority.Constraint{3}.Weight=1;
model.InverseKinematics{1}.Priority.Constraint{3}.TolError=1;
model.InverseKinematics{1}.Priority.Constraint{3}.Target.x='';
model.InverseKinematics{1}.Priority.Constraint{3}.Target.y='';
model.InverseKinematics{1}.Priority.Constraint{3}.Target.z='';

model.InverseKinematics{1}.Priority.Constraint{4}.Name='EL_L';
model.InverseKinematics{1}.Priority.Constraint{4}.Weight=1;
model.InverseKinematics{1}.Priority.Constraint{4}.TolError=1;
model.InverseKinematics{1}.Priority.Constraint{4}.Target.x='';
model.InverseKinematics{1}.Priority.Constraint{4}.Target.y='';
model.InverseKinematics{1}.Priority.Constraint{4}.Target.z='';

model.InverseKinematics{1}.Priority.Constraint{5}.Name='EL_R';
model.InverseKinematics{1}.Priority.Constraint{5}.Weight=1;
model.InverseKinematics{1}.Priority.Constraint{5}.TolError=1;
model.InverseKinematics{1}.Priority.Constraint{5}.Target.x='';
model.InverseKinematics{1}.Priority.Constraint{5}.Target.y='';
model.InverseKinematics{1}.Priority.Constraint{5}.Target.z='';

model.InverseKinematics{1}.Priority.Constraint{6}.Name='RS_L';
model.InverseKinematics{1}.Priority.Constraint{6}.Weight=1;
model.InverseKinematics{1}.Priority.Constraint{6}.TolError=1;
model.InverseKinematics{1}.Priority.Constraint{6}.Target.x='';
model.InverseKinematics{1}.Priority.Constraint{6}.Target.y='';
model.InverseKinematics{1}.Priority.Constraint{6}.Target.z='';

model.InverseKinematics{1}.Priority.Constraint{7}.Name='RS_R';
model.InverseKinematics{1}.Priority.Constraint{7}.Weight=1;
model.InverseKinematics{1}.Priority.Constraint{7}.TolError=1;
model.InverseKinematics{1}.Priority.Constraint{7}.Target.x='';
model.InverseKinematics{1}.Priority.Constraint{7}.Target.y='';
model.InverseKinematics{1}.Priority.Constraint{7}.Target.z='';

model.InverseKinematics{2}.ChainName='Lower Body';
model.InverseKinematics{2}.Priority.UnitaryDeltaTetaMax=0.5;
model.InverseKinematics{2}.Priority.Constraint{1}.Name='ASIS_L';
model.InverseKinematics{2}.Priority.Constraint{1}.Weight=1;
model.InverseKinematics{2}.Priority.Constraint{1}.TolError=1;
model.InverseKinematics{2}.Priority.Constraint{1}.Target.x='';
model.InverseKinematics{2}.Priority.Constraint{1}.Target.y='';
model.InverseKinematics{2}.Priority.Constraint{1}.Target.z='';

model.InverseKinematics{2}.Priority.Constraint{2}.Name='ASIS_R';
model.InverseKinematics{2}.Priority.Constraint{2}.Weight=1;
model.InverseKinematics{2}.Priority.Constraint{2}.TolError=1;
model.InverseKinematics{2}.Priority.Constraint{2}.Target.x='';
model.InverseKinematics{2}.Priority.Constraint{2}.Target.y='';
model.InverseKinematics{2}.Priority.Constraint{2}.Target.z='';

model.InverseKinematics{2}.Priority.Constraint{3}.Name='FEL_L';
model.InverseKinematics{2}.Priority.Constraint{3}.Weight=1;
model.InverseKinematics{2}.Priority.Constraint{3}.TolError=1;
model.InverseKinematics{2}.Priority.Constraint{3}.Target.x='';
model.InverseKinematics{2}.Priority.Constraint{3}.Target.y='';
model.InverseKinematics{2}.Priority.Constraint{3}.Target.z='';

model.InverseKinematics{2}.Priority.Constraint{4}.Name='FEL_R';
model.InverseKinematics{2}.Priority.Constraint{4}.Weight=1;
model.InverseKinematics{2}.Priority.Constraint{4}.TolError=1;
model.InverseKinematics{2}.Priority.Constraint{4}.Target.x='';
model.InverseKinematics{2}.Priority.Constraint{4}.Target.y='';
model.InverseKinematics{2}.Priority.Constraint{4}.Target.z='';

model.InverseKinematics{2}.Priority.Constraint{5}.Name='LM_L';
model.InverseKinematics{2}.Priority.Constraint{5}.Weight=1;
model.InverseKinematics{2}.Priority.Constraint{5}.TolError=1;
model.InverseKinematics{2}.Priority.Constraint{5}.Target.x='';
model.InverseKinematics{2}.Priority.Constraint{5}.Target.y='';
model.InverseKinematics{2}.Priority.Constraint{5}.Target.z='';

model.InverseKinematics{2}.Priority.Constraint{6}.Name='LM_R';
model.InverseKinematics{2}.Priority.Constraint{6}.Weight=1;
model.InverseKinematics{2}.Priority.Constraint{6}.TolError=1;
model.InverseKinematics{2}.Priority.Constraint{6}.Target.x='';
model.InverseKinematics{2}.Priority.Constraint{6}.Target.y='';
model.InverseKinematics{2}.Priority.Constraint{6}.Target.z='';

%file=[RepRPx Subject '\' Subject '_test_command_table.xml'];
file=[RepRPx 'All.CommandTable.xml'];
saveXml(model,file);