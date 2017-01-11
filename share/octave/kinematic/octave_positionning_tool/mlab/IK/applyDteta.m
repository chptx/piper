function posture=applyDteta(posture,dofs,Dteta);
% function posture=applyDteta(posture,dofs,Dteta);
% 
% applique à la posture l'incrément d'angles Dteta aux ddl décrits dans la
% liste dofs
%

%   Gilles Monnier, Altran pour Renault
%   Implementation:
%       Matlab v6.5 r13
%   Toolboxes:
%       general
%		Dépendance externe:
% 			aucune
%   Historique des revisions majeures:
%       Rev 1.0 16/12/2004 : creation

for idof=1:length(dofs),
  idx=find(dofs{idof}=='.');
  Art=dofs{idof}(1:idx-1);
  dd=dofs{idof}(idx+1:end);
  posture.(Art).(dd)=posture.(Art).(dd)+Dteta(idof);
  
end,

return,