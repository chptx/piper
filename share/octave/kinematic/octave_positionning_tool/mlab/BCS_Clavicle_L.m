function [Orig,Q]=BCS_Clavicle_L(ACL,SCL,T8,C7)

axuClavicleL=zeros(3);


% Definition of Z
axuClavicleL(:,3)=ACL-SCL;
axuClavicleL(:,3)=axuClavicleL(:,3)/norm(axuClavicleL(:,3));
%
% Definition of X
axuClavicleL(:,1)=cross(axuClavicleL(:,3),C7-T8);
axuClavicleL(:,1)=axuClavicleL(:,1)/norm(axuClavicleL(:,1));
% Definition of Y
axuClavicleL(:,2)=cross(axuClavicleL(:,3),axuClavicleL(:,1));
axuClavicleL(:,2)=axuClavicleL(:,2)/norm(axuClavicleL(:,2));

Q=axuClavicleL;
Orig=SCL;

end