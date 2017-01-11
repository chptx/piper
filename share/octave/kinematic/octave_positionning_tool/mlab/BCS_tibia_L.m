function [Orig,Q]=BCS_tibia_L(MML,LML,MCL,LCL)

axuTibiaL=zeros(3);
% Definition of Z
axuTibiaL(:,3)=MML-LML;
axuTibiaL(:,3)=axuTibiaL(:,3)/norm(axuTibiaL(:,3));
%
IML=(MML+LML)/2;
%
% Definition of X
[ICL]=(MCL+LCL)/2;
axuTibiaL(:,1)=cross(MML-ICL,LML-ICL);
axuTibiaL(:,1)=axuTibiaL(:,1)/norm(axuTibiaL(:,1));
% Definition of Y
axuTibiaL(:,2)=cross(axuTibiaL(:,3),axuTibiaL(:,1));
axuTibiaL(:,2)=axuTibiaL(:,2)/norm(axuTibiaL(:,2));
%

Q=axuTibiaL;
Orig=IML;
end