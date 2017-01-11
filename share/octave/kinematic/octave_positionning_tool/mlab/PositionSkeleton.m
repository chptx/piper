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
RepStl=[Racine 'Data\Templates\'];
RepModel=[RepMlab 'kinematic\'];


%--add path
addpath([RepMlab 'loadsave\']); 

%--read the kinematic model
model=loadXml([RepModel 'piper_model.xml']);



end
