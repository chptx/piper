function [Orig,Q]=BCS_Radius_R(RSR,USR,ELR)

%
axuRadiusR=zeros(3);
% Definition of Y
axuRadiusR(:,2)=ELR-RSR;
axuRadiusR(:,2)=axuRadiusR(:,2)/norm(axuRadiusR(:,2));
% Definition of X
axuRadiusR(:,1)=cross(USR-RSR,axuRadiusR(:,2));
axuRadiusR(:,1)=axuRadiusR(:,1)/norm(axuRadiusR(:,1));
% Definition of Z
axuRadiusR(:,3)=cross(axuRadiusR(:,1),axuRadiusR(:,2));
axuRadiusR(:,3)=axuRadiusR(:,3)/norm(axuRadiusR(:,3));
%
%
Q=axuRadiusR;
Orig=RSR;

end