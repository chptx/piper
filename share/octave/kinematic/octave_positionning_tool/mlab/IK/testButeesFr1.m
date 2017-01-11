function [posture,NDxPrev,dofs,Wdofs,dofs2,converge]=...
  testButeesFr1(model,posture,NDxPrev,dofs,Wdofs,dofs2);
% posture=testButees(model,posture,dofs,Dteta,...);
% 
% test si des butées sont atteintes et si c'est le cas, on enlève les ddl
% de ceux à tester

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
%     Rev 2.0 09/03/2005 : modification pour généraliser à tous les dof
%     selon les bornes définies dans le model.RangeOfMotion et extension à
%     un mouvement

converge=1;
if nargin==2,
  RoM=model.RangeOfMotion;
  RoMdof=[];
  for iart=1:length(RoM),
    art=RoM(iart).Name;
    for iddl=1:length(RoM(iart).Dof),
      RoMdof(end+1,1:2)=[iart iddl];
    end,%iddl
  end,%iart
  
else,
  RoMdof=zeros(length(dofs),2);
  for idof=1:length(dofs),
    art=dofs{idof}(1:find(dofs{idof}=='.')-1); ddl=dofs{idof}(find(dofs{idof}=='.')+1:end);
    RoMdof(idof,1)=find(strcmp(art,{model.RangeOfMotion.Name}'));
    idx=find(strcmp(ddl,{model.RangeOfMotion(RoMdof(idof,1)).Dof.Name}'));
    if isempty(idx),
      model.RangeOfMotion(RoMdof(idof,1)).Dof(end+1)=...
        struct('Name',ddl,'RoM',[-Inf +Inf]);
      RoMdof(idof,2)=length(model.RangeOfMotion(RoMdof(idof,1)).Dof);
    else, RoMdof(idof,2)=idx;
    end,
  end,
end,

for idof=1:size(RoMdof,1),
  art=model.RangeOfMotion(RoMdof(idof,1)).Name;
  ddl=model.RangeOfMotion(RoMdof(idof,1)).Dof(RoMdof(idof,2)).Name;
  RoM=model.RangeOfMotion(RoMdof(idof,1)).Dof(RoMdof(idof,2)).RoM;
  
  try, id1=find(posture.(art).(ddl)<RoM(1));
  catch, continue,
  end,
  posture.(art).(ddl)(id1)=RoM(1);
  id2=find(posture.(art).(ddl)>RoM(2));
  posture.(art).(ddl)(id2)=RoM(2);
  
  if nargin>2,
    if ~isempty(id1) | ~isempty(id2),
      jdof=find(strcmp(dofs,[art '.' ddl]));
      dofs2(find(strcmp(dofs{jdof},dofs2)))=[];
      dofs(jdof)=[]; Wdofs(jdof)=[];
      NDxPrev=Inf*NDxPrev;
      converge=0;
    end,
  end,
  
end,

% idof=find(strcmp('GKNR.ry',dofs));
% if ~isempty(idof),
%   if posture.GKNR.ry<0,%2,
%     posture.GKNR.ry=0;%2;
%     dofs(idof)=[]; Wdofs(idof)=[];
%     idof=find(strcmp('GKNR.ry',dofs2)); dofs2(idof)=[];
%   end,
% end,
% 
% idof=find(strcmp('GKNL.ry',dofs));
% if ~isempty(idof),
%   if posture.GKNL.ry<0,%2,
%     posture.GKNL.ry=0;%2;
%     dofs(idof)=[]; Wdofs(idof)=[];
%     idof=find(strcmp('GKNL.ry',dofs2)); dofs2(idof)=[];
%   end,
% end,
% 
% idof=find(strcmp('GSBR.rz',dofs));
% if ~isempty(idof),
%   if posture.GSBR.rz<-15,
%     posture.GSBR.rz=-15;
%     dofs(idof)=[]; Wdofs(idof)=[];
%     idof=find(strcmp('GSBR.rz',dofs2)); dofs2(idof)=[];
%   elseif posture.GSBR.rz>35,
%     posture.GSBR.rz=35;
%     dofs(idof)=[]; Wdofs(idof)=[];
%     idof=find(strcmp('GSBR.rz',dofs2)); dofs2(idof)=[];
%   end,
% end,
% 
% idof=find(strcmp('GSBR.ry',dofs));
% if ~isempty(idof),
%   if posture.GSBR.ry<-15,
%     posture.GSBR.ry=-15;
%     dofs(idof)=[]; Wdofs(idof)=[];
%     idof=find(strcmp('GSBR.ry',dofs2)); dofs2(idof)=[];
%   elseif posture.GSBR.ry>25,
%     posture.GSBR.ry=25;
%     dofs(idof)=[]; Wdofs(idof)=[];
%     idof=find(strcmp('GSBR.ry',dofs2)); dofs2(idof)=[];
%   end,
% end,
% 
% idof=find(strcmp('GSBL.rz',dofs));
% if ~isempty(idof),
%   if posture.GSBL.rz<-15,
%     posture.GSBL.rz=-15;
%     dofs(idof)=[]; Wdofs(idof)=[];
%     idof=find(strcmp('GSBL.rz',dofs2)); dofs2(idof)=[];
%   elseif posture.GSBL.rz>35,
%     posture.GSBL.rz=35;
%     dofs(idof)=[]; Wdofs(idof)=[];
%     idof=find(strcmp('GSBL.rz',dofs2)); dofs2(idof)=[];
%   end,
% end,
% 
% idof=find(strcmp('GSBL.ry',dofs));
% if ~isempty(idof),
%   if posture.GSBL.ry<-25,
%     posture.GSBL.ry=-25;
%     dofs(idof)=[]; Wdofs(idof)=[];
%     idof=find(strcmp('GSBL.ry',dofs2)); dofs2(idof)=[];
%   elseif posture.GSBL.ry>15,
%     posture.GSBL.ry=15;
%     dofs(idof)=[]; Wdofs(idof)=[];
%     idof=find(strcmp('GSBL.ry',dofs2)); dofs2(idof)=[];
%   end,
% end,

return,
