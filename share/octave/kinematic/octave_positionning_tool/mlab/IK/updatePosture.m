function posture=updatePosture(model,cmtb,posture,ang,ifr)
% function posture=updatePosture(model,cmtb,posture,ang,ifr)
% 
%

%   Gilles Monnier, Altran pour Renault
%   Implementation:
%       Matlab v6.5 r13
%   Toolboxes:
%       general
%		Dépendance externe:
% 			aucune
%   Historique des revisions majeures:
%       Rev 1.0 29/08/2004 : creation
%       Rev 2.0 23/12/2004 : prise en compte des angles qui ne sont pas
%       utilisés par la cinématique inverse

if nargin<4, ifr=1; end,

%on récupère tous les ddls du modèle
Arts=fieldnames(model.kinematic); ArtModel={};
for ia=1:length(Arts),
  dofs=fieldnames(ang.(Arts{ia}));
  for id=1:length(dofs),
    ArtModel{end+1,1}=[Arts{ia} '.' dofs{id}];
  end,
end,

%on les compare ensuite à ceux utilisés par les chaines
IK=cmtb.InverseKinematics; ArtCh={};
for ich=1:length(IK),
  %verification que la section est dans la bonne période
  if isfield(IK,'Period'),
    if ifr<IK(ich).Period.StartingFrame | ifr>IK(ich).Period.EndingFrame,
      continue,
    end,
  end,
  
  idx=find(strcmp(IK(ich).ChainName,{cmtb.Chains.ChainName}'));
  Arts={cmtb.Chains(idx).Articulation.Name}';
  for ia=1:length(Arts),
    if ~isempty(cmtb.Chains(idx).Articulation(ia).Dof),
      dofs={cmtb.Chains(idx).Articulation(ia).Dof.Name}';
      for id=1:length(dofs),
        ArtCh{end+1,1}=[Arts{ia} '.' dofs{id}];
      end,
    end,
  end,
end,

for iDof=1:length(ArtModel)
  idx=find(strcmp(ArtModel{iDof},ArtCh));
  
  if isempty(idx),
    idx=find(ArtModel{iDof}=='.');
    posture.(ArtModel{iDof}(1:idx-1)).(ArtModel{iDof}(idx+1:end))=...
      ang.(ArtModel{iDof}(1:idx-1)).(ArtModel{iDof}(idx+1:end))(ifr);
    
  end,
end

return,