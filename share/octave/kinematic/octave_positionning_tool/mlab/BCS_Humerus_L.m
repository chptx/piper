function [Orig,Q]=BCS_Humerus_L(ELL,EML,fileRotuleHumerusL)

[centre_humerusL] = sphere_fitting(3,0,fileRotuleHumerusL);
GHL=centre_humerusL;
[centre_elbowL]=(EML+ELL)/2;
%
axuHumerusL=zeros(3);
%Definition of Y
axuHumerusL(:,2)=GHL-centre_elbowL;
axuHumerusL(:,2)=axuHumerusL(:,2)/norm(axuHumerusL(:,2));
%
%Definition of X
dEL= EML-ELL;
axuHumerusL(:,1)=cross(axuHumerusL(:,2),dEL);
axuHumerusL(:,1)=axuHumerusL(:,1)/norm(axuHumerusL(:,1));
%
%Definition of Z
axuHumerusL(:,3)= cross(axuHumerusL(:,1),axuHumerusL(:,2));
axuHumerusL(:,3)= axuHumerusL(:,3)/norm(axuHumerusL(:,3));
%
Q=axuHumerusL;
Orig=GHL;

end