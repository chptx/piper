function Teta=getAngle(ang,dofs,ifr);
% function Teta=getAngle(ang,dofs,ifr);
% 
% renvoie les angle Teta des ddl décrits dans la
% liste dofs pour une frame donnée
%

%   Gilles Monnier, Altran pour Renault
%   Implementation:
%       Matlab v6.5 r13
%   Toolboxes:
%       general
%		Dépendance externe:
% 			aucune
%   Historique des revisions majeures:
%       Rev 1.0 21/12/2004 : creation

if ifr<1, ifr=1; end;
Teta=[];
for idof=1:length(dofs),
  idx=find(dofs{idof}=='.');
  Art=dofs{idof}(1:idx-1);
  dd=dofs{idof}(idx+1:end);
  tmp=ang.(Art).(dd);
  Teta=[Teta tmp(ifr)];
end,

return,