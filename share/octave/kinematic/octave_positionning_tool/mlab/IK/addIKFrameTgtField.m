function Cmtb=addIKFrameTgtField(model,Cmtb,tgt,refKF);
% Cmtb=addIKFrameTgtField(model,Cmtb,tgt,refKF);
% 
% Ajoute au champ IK (InverseKinematics) pour chaque posture :
%     la définition de l'effecteur final
%     les valeurs cibles à suivre par ces effecteurs

%   Gilles Monnier, Altran pour Renault
%
%   Implementation:
%       Matlab v6.5 r13
%   Toolboxes:
%       general
%   Dependance externes:
%     
%   Historique des revisions majeures:
%     v1.0 : creation, 16/11/2004
%     v1.1 : modification, 02/03/2005 - ajout des valeurs des frames en cas
%     d'un champ Period

joints=fieldnames(model.kinematic);
BodyName=cell(length(joints),1); ShortBodyName=BodyName;
for ijt=1:length(joints),
  BodyName{ijt,1}=lower(model.kinematic.(joints{ijt}).BodyName);
  ShortBodyName{ijt,1}=lower(model.kinematic.(joints{ijt}).ShortBodyName);
end,

for ich=1:length(Cmtb.InverseKinematics),
  IK=Cmtb.InverseKinematics(ich);
  
  if isfield(IK,'Period'),
    SFN=IK.Period.StartingFrameName;
    idS=find(strcmp(SFN,{refKF.FrameName}'));
    if isempty(idS), error(['Frame ' SFN ' unknown']); end,
    Cmtb.InverseKinematics(ich).Period.StartingFrame=refKF(idS).Value;
    EFN=IK.Period.EndingFrameName;
    idE=find(strcmp(EFN,{refKF.FrameName}'));
    if isempty(idE), error(['Frame ' EFN ' unknown']); end,
    Cmtb.InverseKinematics(ich).Period.EndingFrame=refKF(idE).Value;
    
  end,
  unused_mrk_indexes = [];
  for ipr=1:length(IK.Priority),
    Pr=IK.Priority(ipr);
    if ~isfield(Pr,'Constraint'), continue, end,
    for iee=1:length(Pr.Constraint),
      TgtName=Pr.Constraint(iee).Name;
      
      NameList={};
      for ie=1:length(tgt.Trajectory),
        NameList{end+1,1}=lower(tgt.Trajectory(ie).EndEffector.Name);
      end,
      idTgt=find(strcmp(lower(TgtName),NameList));
      if isempty(idTgt),
        warning(['No such EndEffector Name: ' TgtName ' Linked to Manikin']);
        unused_mrk_indexes = [unused_mrk_indexes iee];
      else,      
        eff=tgt.Trajectory(idTgt).EndEffector;
        switch lower(eff.Type),
          case 'joint',
            eff.BodyName=model.kinematic.(eff.Name).BodyName;
          case 'remarkable',
            eff.BodyName=model.kinematic.(model.remarkable.(eff.Name).ref_joint).BodyName;
          case 'skinpoint',
            SBodyName=eff.Name(1:end-4);
            eff.BodyName=SBodyName;
        end,
        idxjt=find(strcmp(lower(eff.BodyName),BodyName));
        if isempty(idxjt),
          idxjt=find(strcmp(lower(eff.BodyName),ShortBodyName));
        end,
        if isempty(idxjt), error(['No such bodyname: ' eff.BodyName]); end,
        eff.indexJoint=idxjt;
        
        Cmtb.InverseKinematics(ich).Priority(ipr).Constraint(iee).EndEffector=eff;
        dims=fieldnames(Pr.Constraint(iee).Target);
        for id=1:length(dims),
          if isempty(Cmtb.InverseKinematics(ich).Priority(ipr).Constraint(iee).Target.(dims{id})),
          Cmtb.InverseKinematics(ich).Priority(ipr).Constraint(iee).Target.(dims{id})=...
            tgt.Trajectory(idTgt).Target.(dims{id});
          else,
            1;
          end,
        end,
      end,
    end, %iee
    Cmtb.InverseKinematics(ich).Priority(ipr).Constraint(unused_mrk_indexes) = [];
  end, %ipr
end, %ich
