function [P,DTeta]=CoordinationNullSpace(model,posture,dofs,dim,ICL);
% [P,DTeta]=CoordinationNullSpace(model,posture,dofs,dim);
% 
% calcul de la Jacobienne d'angles donnés pour les fonctions de
% coordination definie dans le modele
% ainsi que le Delta à réaliser

%   Gilles Monnier, Altran pour Renault
%   Implementation:
%       Matlab v6.5 r13
%   Toolboxes:
%       general
%		Dépendances externes:
%   Historique des revisions majeures:
%       Rev 1.0 07/08/2006 : creation
% 

P=eye(length(dofs));
if ~isfield(model,'CoordinationLaws')|isempty(model.CoordinationLaws),
  P=eye(length(dofs)); DTeta=[];
  return,
end,
DTeta=zeros(length(dofs),length(model.CoordinationLaws));
if nargin<5, ICL=1:length(model.CoordinationLaws); end,
for icl=ICL,
  % si la chaine controllee ne comporte pas de ddl coordonne, on continue
  if isempty(find(strcmp(dofs,model.CoordinationLaws(icl).DofRelations(1).DofName))),
    continue,
  end,
  
  % calcul du DTeta et des derivees
  [DTeta(:,icl),Der]=DofCoordination(model,posture,dofs,dim,icl);
  
  Picl=eye(length(dofs)); Ptmp=pinv(Der')*Der';
  [idlw,idcol]=find(Der~=0); idlw=unique(idlw);
  Picl(idlw,idlw)=Ptmp(idlw,idlw);
%   for idof=idlw', Picl(:,idof)=Ptmp(:,idof); end,
  JPJ=eye(length(dofs))-Picl;
  P=P-JPJ;
end, %ifunc

DTeta=sum(DTeta,2);
DTeta=DTeta-P*DTeta;

return,
