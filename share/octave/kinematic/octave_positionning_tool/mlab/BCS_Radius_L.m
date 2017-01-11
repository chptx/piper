function [Orig,Q]=BCS_Radius_L(RSL,USL,ELL)


%
axuRadiusL=zeros(3);
% Definition of Y
axuRadiusL(:,2)=ELL-RSL;
axuRadiusL(:,2)=axuRadiusL(:,2)/norm(axuRadiusL(:,2));
% Definition of X
axuRadiusL(:,1)=cross(RSL-USL,axuRadiusL(:,2));
axuRadiusL(:,1)=axuRadiusL(:,1)/norm(axuRadiusL(:,1));
% Definition of Z
axuRadiusL(:,3)=cross(axuRadiusL(:,1),axuRadiusL(:,2));
axuRadiusL(:,3)=axuRadiusL(:,3)/norm(axuRadiusL(:,3));
%
Q=axuRadiusL;
Orig=RSL;

end