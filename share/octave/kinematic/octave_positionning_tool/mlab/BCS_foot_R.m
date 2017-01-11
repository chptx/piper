function [Orig,Q]=BCS_foot_R(MMR,LMR,MCR,LCR)


axuFootR=zeros(3);

IMR=(MMR+LMR)/2;
[ICR]=(MCR+LCR)/2;

%
% Definition of Y
axuFootR(:,2)=ICR-IMR;
axuFootR(:,2)=axuFootR(:,2)/norm(axuFootR(:,2));

% Definition of X
axuFootR(:,1)=cross(MCR-IMR,LCR-IMR);
axuFootR(:,1)=axuFootR(:,1)/norm(axuFootR(:,1));

% Definition of Z
axuFootR(:,3)=cross(axuFootR(:,1),axuFootR(:,2));
axuFootR(:,3)=axuFootR(:,3)/norm(axuFootR(:,3));
%


Q=axuFootR;
Orig=IMR;

end