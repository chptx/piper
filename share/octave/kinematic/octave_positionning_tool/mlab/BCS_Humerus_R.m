function [Orig,Q]=BCS_Humerus_R(ELR,EMR,fileRotuleHumerusR)

%
[centre_humerusR] = sphere_fitting(3,0,fileRotuleHumerusR);
GHR=centre_humerusR;
[centre_elbowR]=(EMR+ELR)/2;
%
axuHumerusR=zeros(3);
%Definition of Y
axuHumerusR(:,2)=GHR-centre_elbowR;
axuHumerusR(:,2)=axuHumerusR(:,2)/norm(axuHumerusR(:,2));
%
%Definition of X
dER= ELR-EMR;
axuHumerusR(:,1)=cross(axuHumerusR(:,2),dER);
axuHumerusR(:,1)=axuHumerusR(:,1)/norm(axuHumerusR(:,1));
%
%Definition of Z
axuHumerusR(:,3)= cross(axuHumerusR(:,1),axuHumerusR(:,2));
axuHumerusR(:,3)= axuHumerusR(:,3)/norm(axuHumerusR(:,3));
%
Q=axuHumerusR;
Orig=GHR;

end