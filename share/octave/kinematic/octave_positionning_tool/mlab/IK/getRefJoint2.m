function [ref_joint,joints]=getRefJoint2(model,eff)
% [ref_joint,joints]=getRefJoint2(model,eff);
% 
% renvoie le joint sur lequel se situe les effecteurs (a partir du bodyname)
% ainsi que tous les joints jusqu'à la racine

%   Gilles Monnier, INRETS, Altran pour Renault
%
%   Implementation:
%       Matlab v6.5 r13
%   Toolboxes:
%       general
%   Dépendances externes:
%     aucune
%   Historique des revisions majeures:
%     Rev 1.0 18/01/2005 : creation

for iee=1:length(eff),
  switch lower(eff{iee}.Type),
    case 'joint',
      BodyName=model.kinematic.(eff{iee}.Name).BodyName;
    case 'remarkable',
     BodyName=model.kinematic.(model.remarkable.(eff{iee}.Name).ref_joint).BodyName;
    case 'skinpoint',
      BodyName=eff{iee}.Name(1:end-4);
    case 'user',
      BodyName=eff{iee}.BodyName;
  end,
  
  joints=fieldnames(model.kinematic);
  for ijt=1:length(joints),
    jName=lower(model.kinematic.(joints{ijt}).BodyName);
    if isequal(jName,lower(BodyName)), break; end,
    jSName=lower(model.kinematic.(joints{ijt}).ShortBodyName);
    if isequal(jSName,lower(BodyName)), break; end,
  end,
  ref_joint{iee}=joints{ijt};
end,

ref_joint=unique(ref_joint);

%on ne garde que ceux de différentes chaines
kinematic=model.kinematic;
joints={};
for iref=1:length(ref_joint),
  
  ref=ref_joint{iref};
  while ~isequal(ref,'') & isempty(find(strcmp(ref,joints))),
    if isequal(ref,ref_joint{iref}), ideb=length(joints)+1; end,
    joints{end+1,1}=ref;
    ref=kinematic.(ref).ref_joint;
  end,
  if ~isequal(ref,ref_joint{iref}),
    joints(ideb:end)=joints(end:-1:ideb);
  end,
end,

%joints=joints(end:-1:1);
return,