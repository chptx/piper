function [Orig,Q]=BCS_Scapula_R(AAR,TSR,AIR)


axuScapulaR=zeros(3);
% Definition of Z
axuScapulaR(:,3)=AAR-TSR;
axuScapulaR(:,3)=axuScapulaR(:,3)/norm(axuScapulaR(:,3));
% Definition of X
axuScapulaR(:,1)=cross(axuScapulaR(:,3),AIR-TSR);
axuScapulaR(:,1)=axuScapulaR(:,1)/norm(axuScapulaR(:,1));
% Definition of Y
axuScapulaR(:,2)=cross(axuScapulaR(:,3),axuScapulaR(:,1));
axuScapulaR(:,2)=axuScapulaR(:,2)/norm(axuScapulaR(:,2));

Orig=AAR;
Q=axuScapulaR;

end