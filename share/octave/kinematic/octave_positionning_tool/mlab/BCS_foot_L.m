function [Orig,Q]=BCS_foot_L(MML,LML,MCL,LCL)


axuFootL=zeros(3);

IML=(MML+LML)/2;
[ICL]=(MCL+LCL)/2;

%
% Definition of Y
axuFootL(:,2)=ICL-IML;
axuFootL(:,2)=axuFootL(:,2)/norm(axuFootL(:,2));

% Definition of X
axuFootL(:,1)=cross(LCL-IML,MCL-IML);
axuFootL(:,1)=axuFootL(:,1)/norm(axuFootL(:,1));

% Definition of Z
axuFootL(:,3)=cross(axuFootL(:,1),axuFootL(:,2));
axuFootL(:,3)=axuFootL(:,3)/norm(axuFootL(:,3));
%


Q=axuFootL;
Orig=IML;
end