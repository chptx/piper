function [Orig,Q]=BCS_femur_L(FEML,FELL,fileRotuleFemurL,fileRotulePelvisL)
%Body Cordinate System of femur

[centre_hipL]=sphere_fitting(2,0,fileRotuleFemurL,fileRotulePelvisL);
%
axuFemurL=zeros(3);
%
%Definition of Y
axuFemurL(:,2)=centre_hipL-(FEML+FELL)/2;
axuFemurL(:,2)=axuFemurL(:,2)/norm(axuFemurL(:,2));
%Definition of X
axuFemurL(:,1)= cross(axuFemurL(:,2),FEML-FELL);
axuFemurL(:,1)= axuFemurL(:,1)/norm(axuFemurL(:,1));
%Definition of Z
axuFemurL(:,3)=cross(axuFemurL(:,1),axuFemurL(:,2));
axuFemurL(:,3)=axuFemurL(:,3)/norm(axuFemurL(:,3));

Orig=centre_hipL;
Q=axuFemurL;
end