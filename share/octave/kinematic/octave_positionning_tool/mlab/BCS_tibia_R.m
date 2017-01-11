function [Orig,Q]=BCS_tibia_R(MMR,LMR,MCR,LCR)


axuTibiaR=zeros(3);
% Definition of Z
axuTibiaR(:,3)=LMR-MMR;
axuTibiaR(:,3)=axuTibiaR(:,3)/norm(axuTibiaR(:,3));
%
IMR=(MMR+LMR)/2;
%
% Definition of X
[ICR]=(MCR+LCR)/2;
%
axuTibiaR(:,1)=cross(LMR-ICR,MMR-ICR);
axuTibiaR(:,1)=axuTibiaR(:,1)/norm(axuTibiaR(:,1));
%
% Definition of Y
axuTibiaR(:,2)=cross(axuTibiaR(:,3),axuTibiaR(:,1));
axuTibiaR(:,2)=axuTibiaR(:,2)/norm(axuTibiaR(:,2));

Q=axuTibiaR;
Orig=IMR;
end