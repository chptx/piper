function [Orig,Q]=BCS_Clavicle_R(ACR,SCR,T8,C7)



axuClavicleR=zeros(3);
% Definition of Z
axuClavicleR(:,3)=ACR-SCR;
axuClavicleR(:,3)=axuClavicleR(:,3)/norm(axuClavicleR(:,3));
% Definition of X
axuClavicleR(:,1)=cross(axuClavicleR(:,3),C7-T8);
axuClavicleR(:,1)=axuClavicleR(:,1)/norm(axuClavicleR(:,1));

% Definition of Y
axuClavicleR(:,2)=cross(axuClavicleR(:,3),axuClavicleR(:,1));
axuClavicleR(:,2)=axuClavicleR(:,2)/norm(axuClavicleR(:,2));



%
Q=axuClavicleR;
Orig=SCR;

end