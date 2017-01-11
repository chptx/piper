function [Orig,Q]=BCS_Scapula_L(AAL,TSL,AIL)


axuScapulaL=zeros(3);
% Definition of Z
axuScapulaL(:,3)=TSL-AAL;
axuScapulaL(:,3)=axuScapulaL(:,3)/norm(axuScapulaL(:,3));
% Definition of X
axuScapulaL(:,1)=cross(axuScapulaL(:,3),AIL-TSL);
axuScapulaL(:,1)=axuScapulaL(:,1)/norm(axuScapulaL(:,1));
% Definition of Y
axuScapulaL(:,2)=cross(axuScapulaL(:,3),axuScapulaL(:,1));
axuScapulaL(:,2)=axuScapulaL(:,2)/norm(axuScapulaL(:,2));
%
Orig=AAL;
Q=axuScapulaL;
end