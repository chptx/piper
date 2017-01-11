function [dofs,dofs2,W]=getDofs(ChainName,Chains);
% [dofs,dofs2,W]=getDofs(ChainName,Chains);
% 
% renvoie les ddl mise en jeu pour une chaine donnée (ainsi que ceux à
% utiliser pour le deuxième terme et les poids associés)

%   Gilles Monnier, INRETS, Altran pour Renault
%
%   Implementation:
%       Matlab v6.5 r13
%   Toolboxes:
%       general
%   Dépendances externes:
%     
%   Historique des revisions majeures:
%     Rev 1.0 18/01/2005 : creation



jch=find(strcmp(ChainName,{Chains.ChainName}));
Art=Chains(jch).Articulation;

dofs={}; W=[]; dofs2={};
for iart=1:length(Art),
  dd=Art(iart).Dof;
  
  for id=1:length(dd),
    
    dofs{end+1,1}=[Art(iart).Name '.' Art(iart).Dof(id).Name];
    W=[W ; Art(iart).Dof(id).Weight];
    
    if Art(iart).Dof(id).RefPosture,
      dofs2{end+1,1}=[Art(iart).Name '.' Art(iart).Dof(id).Name];
    end, %if
  end, %id
end, %iart

return,
