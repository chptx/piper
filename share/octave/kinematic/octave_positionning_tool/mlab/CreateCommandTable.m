function Cmtb=CreateCommandTable(...
  model,refKF,TrjF,AngRefF,RefPostDir,CmtbIniF,CP,simExp,KFOnly,Geometry)
% fonction interprettant le tableau de commande de la tache et ajoute les
% elements du mouvement referentiel:
%   les frames des FrameName
%   les postures de la mains
%   les trajectoires (Target) à suivre par les end-effectors
%   eventuelement les objets dans le champ ObjectRelation
% 

%   Gilles Monnier, Altran pour Renault
%
%   Implementation:
%       Matlab v6.5 r13
%   Toolboxes:
%       general
%   Dependance externes:
%   Historique des revisions majeures:
%       v1.0 : 18/10/2004 : creation
%       v1.1 : 15/11/2004 : prise en compte du champ EstimatedPosture
%       v2.0 : 23/12/2004 : le tableau de commande change de format et est
%       composé de 4 champs principaux : Version, Chains, DirectKinematics
%       et InverseKinematics
%       v2.1 : 10/06/2005 : ajout de la possibilité ObjectRelation


if isstr(CmtbIniF),
  fprintf(1,'Lecture du tableau de commande\n');
  Cmtb=loadXml(CmtbIniF);
else, Cmtb=CmtbIniF; end,

if isfield(Cmtb,'DirectKinematics'),
  if isstr(simExp), dim=load_dim(model,simExp); end,
  In.Geometry=Geometry; In.angref=AngRefF;
  In.dim=dim;
  In.kftb=refKF;
  % fprintf(1,'Ajout au tableau de commande des postures estimées\n');
  Cmtb=addDKPostureField(model,Cmtb,refKF,RefPostDir,AngRefF,CP,In);
end,

if isstr(TrjF),
  fprintf(1,'Lecture des trajectoires\n'); tgt=loadXml(TrjF);
else, tgt=TrjF; end,
% fprintf(1,'Ajout des trajectoires à suivre par les effecteurs au tableau de commande\n');
Cmtb=addIKFrameTgtField(model,Cmtb,tgt,refKF);

% Ajout des contraintes avec des objets si il y en a de défini dans les
% ControlPoints et des périodes si elles sont définies
if ~isempty(CP),
  Cmtb=addCmtbCPObjectConstraint(Cmtb,CP,refKF);
end,

Cmtb=addCmtbObjectField(model,Cmtb,Geometry,simExp);

if isfield(Cmtb,'KeyPostures') | KFOnly,
  % fprintf(1,'Ajout au tableau de commande des postures contraintes clefs\n');
  Cmtb=addPKPostureField(model,Cmtb,CP,refKF,AngRefF,simExp,KFOnly);
end,



return,
