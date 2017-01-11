function Cmtb=addDKPostureField(model,Cmtb,kftb,pathEP,AngRefF,CP,In)
% Cmtb=addDKPostureField(model,Cmtb,kftb,pathEP,[AngRefF],[CP],[In])
% 
% Ajoute au champ DK (DirectKinematics) pour chaque posture :
%     les valeurs des frames clefs (champ frame)
%     les valeurs des angles articulaires (champ posture)

%   Gilles Monnier, Adrien Chameroy, Altran pour Renault
%
%   Implementation:
%       Matlab v6.5 r13
%   Toolboxes:
%       general
%   Dependance externes:
%     
%   Historique des revisions majeures:
%     v1.0 : creation, 16/11/2004
%     v1.1 : 25/06/2007 : Possibilité de faire dépendre la posture
%     référentielle d'un paramètre

Chains=Cmtb.Chains;
if ~isfield(Cmtb,'DirectKinematics'), return, end,
DK=Cmtb.DirectKinematics;
if ~isempty(AngRefF),
  if ischar(AngRefF), angref=load_mvt(model,AngRefF);
  else angref=AngRefF;
  end,
end,

for ikf=1:length(kftb),
  KF.(kftb(ikf).FrameName)=kftb(ikf).Value;
end,

for ich=1:length(DK),  
  jch=find(strcmp(DK(ich).ChainName,{Chains.ChainName}));
  if isempty(jch), error(['Undefined chain: ' DK(ich).ChainName]); end,
  Art=Chains(jch).Articulation;
  
  pos=DK(ich).Posture;
  for iP=1:length(pos),
    if exist('angref'),
      kf=min(max(1,evalStr(pos(iP).FrameName,KF)),angref.nFrames);
    else
      kf=evalStr(pos(iP).FrameName,KF);
    end,
    Cmtb.DirectKinematics(ich).Posture(iP).Frame=kf;
%     disp('lecture de la posture utilisée pour la cinématique directe :');
    if isequal(pos(iP).PostureName,'Referential'),
      posture=onePosture(angref,kf);
    elseif ischar(pos(iP).PostureName),
      flagCP=0;
      if nargin>5 && isfield(CP,'DirectKinematics'),
        iCP=find(strcmp({CP.DirectKinematics.Name},pos(iP).PostureName));
        if ~isempty(iCP),
          flagCP=1;
          posture=onePosture(angref,kf);
          for iArt=1:length(CP.DirectKinematics(iCP).Arts),
            Articulation=CP.DirectKinematics(iCP).Arts(iArt).Name;
            Dofs=CP.DirectKinematics(iCP).Arts(iArt).Dofs;
            for iDof=1:length(Dofs),
              dof=Dofs(iDof).Name;
              if ischar(Dofs(iDof).Value),
                posture.(Articulation).(dof)=evalStr(Dofs(iDof).Value,In);
              else
                posture.(Articulation).(dof)=Dofs(iDof).Value;
              end,%isstr
            end,%iDof
          end,%iArt
        end,%isempty(iCP)
      end,%isfield(CP,'DirectKinematics')
      if ~flagCP,
        nf=fullfile(pathEP,[pos(iP).PostureName model.filemngt.mvt.ext]); %disp(nf);
        % posture=loadRmr(nf,'structVal');
        posture=load_mvt(model,nf);
      end,%~flagCP
    else
      posture=pos(iP).PostureName;
    end,
    
    arts={Art.Name}';
    for ia=1:length(Art),
      if ~isempty(Art(ia).Dof),
        dofs={Art(ia).Dof.Name};
        for idof=1:length(Art(ia).Dof),
          Cmtb.DirectKinematics(ich).Posture(iP).Posture.(arts{ia}).(dofs{idof})=...
            posture.(arts{ia}).(dofs{idof});
        end,
      end,
    end,
  end,
end,
return,
