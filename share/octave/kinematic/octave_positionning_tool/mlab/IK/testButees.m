function [posture,NDxPrev,dofs,Wdofs,dofs2,converge]=...
  testButees(model,posture,varargin);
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
    
    NDxPrev=varargin{1};dofs=varargin{2};Wdofs=varargin{3};dofs2=varargin{4};postureP=varargin{5};
  RoMdof=zeros(length(dofs),2);
  
  for idof=1:length(dofs),
    art=dofs{idof}(1:find(dofs{idof}=='.')-1); 
    ddl=dofs{idof}(find(dofs{idof}=='.')+1:end);  
    
    RoMdof(idof,1)=find(strcmp(art,{model.RangeOfMotion.Name}'));
 
    idx=find(strcmp(ddl,{model.RangeOfMotion(RoMdof(idof,1)).Dof.Name}'));
    if isempty(idx),
      model.RangeOfMotion(RoMdof(idof,1)).Dof(end+1)=...
        struct('Name',ddl,'RoM',[-Inf +Inf]);
      RoMdof(idof,2)=length(model.RangeOfMotion(RoMdof(idof,1)).Dof);
    else, RoMdof(idof,2)=idx;
    end,
  end, %idof
end,

for idof=1:size(RoMdof,1),
  postureIni=posture;
  art=model.RangeOfMotion(RoMdof(idof,1)).Name;
  ddl=model.RangeOfMotion(RoMdof(idof,1)).Dof(RoMdof(idof,2)).Name;
  RoM=model.RangeOfMotion(RoMdof(idof,1)).Dof(RoMdof(idof,2)).RoM;
  
  try, id1=find(posture.(art).(ddl)<RoM(1)); catch, continue, end,
  if ~isempty(id1),
    if nargin>2,
      Rap=(postureP.(art).(ddl)(id1)-RoM(1))/...
        (postureP.(art).(ddl)(id1)-postureIni.(art).(ddl)(id1)); end,
    posture.(art).(ddl)(id1)=RoM(1);
  end,
  id2=find(posture.(art).(ddl)>RoM(2));
  if ~isempty(id2),
    if nargin>2,
      Rap=(postureP.(art).(ddl)(id2)-RoM(2))/...
        (postureP.(art).(ddl)(id2)-postureIni.(art).(ddl)(id2)); end,
    posture.(art).(ddl)(id2)=RoM(2);
  end,
  
  if nargin>2,
    if ~isempty(id1) | ~isempty(id2),
      jdof=find(strcmp(dofs,[art '.' ddl]));
      dofs2(find(strcmp(dofs{jdof},dofs2)))=[];
      dofs(jdof)=[]; Wdofs(jdof)=[];
      NDxPrev=Inf*NDxPrev;
      converge=0;
      
      for jdof=1:size(RoMdof,1),
        if idof==jdof, continue, end,
        ART=model.RangeOfMotion(RoMdof(jdof,1)).Name;
        DDL=model.RangeOfMotion(RoMdof(jdof,1)).Dof(RoMdof(jdof,2)).Name;
        posture.(ART).(DDL)=postureP.(ART).(DDL)+Rap*(postureIni.(ART).(DDL)-postureP.(ART).(DDL));
      end, %jdof
    end,
  end,
  
end,
return,
