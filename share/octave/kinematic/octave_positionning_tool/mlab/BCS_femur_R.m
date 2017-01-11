function [Orig,Q]=BCS_femur_R(FEMR,FELR,fileRotuleFemurR,fileRotulePelvisR)
%Body Cordinate System of femur

%
%disp fileRotuleFemurR
%disp fileRotulePelvisR
[centre_hipR]=sphere_fitting(2,0,fileRotuleFemurR,fileRotulePelvisR);
%
%disp centre_hipR
axuFemurR=zeros(3);
%
%Definition of Y
axuFemurR(:,2)=centre_hipR-(FEMR+FELR)/2;
axuFemurR(:,2)=axuFemurR(:,2)/norm(axuFemurR(:,2));
%Definition of X
axuFemurR(:,1)= cross(axuFemurR(:,2),FELR-FEMR);
axuFemurR(:,1)= axuFemurR(:,1)/norm(axuFemurR(:,1));
%Definition of Z
axuFemurR(:,3)=cross(axuFemurR(:,1),axuFemurR(:,2));
axuFemurR(:,3)=axuFemurR(:,3)/norm(axuFemurR(:,3));

Orig=centre_hipR
Q=axuFemurR
end