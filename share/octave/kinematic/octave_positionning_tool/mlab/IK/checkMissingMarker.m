function angsim=checkMissingMarker(model,angsim,angref,OutCmtb);
% angsim=checkMissingMarker(model,angsim,angref,OutCmtb);
% 
% verifie si les angles sont egaux au mouvement ref et dans ce cas
% interpole entre deux valeurs 

%   Gilles Monnier, Altran pour Renault
%
%   Implementation:
%       Matlab v6.5 r13
%   Toolboxes:
%       general
%   Dépendances externes:
%   Historique des revisions majeures:
%     Rev 1.0 16/03/2007 : creation

% clear
% load data %OutCmtb angref angsim model

% identification des ddl à checker
IK=OutCmtb.InverseKinematics;
ddl={};
for ich=1:length(IK),
  CHName=IK(ich).ChainName;
  jch=find(strcmp(CHName,{OutCmtb.Chains.ChainName}'));
  for iart=1:length(OutCmtb.Chains(jch).Articulation),
    Art=OutCmtb.Chains(jch).Articulation(iart).Name;
    for idof=1:length(OutCmtb.Chains(jch).Articulation(iart).Dof),
      ddl(end+1,1:2)={Art OutCmtb.Chains(jch).Articulation(iart).Dof(idof).Name};
    end,%idof
  end,%iart
end, %ich

% ddl={'RSHaCPr' 'ry';'SBoT3' 'rz';'SBoT6' 'rz'};

for idof=1:size(ddl,1),
  
  Ref=angref.(ddl{idof,1}).(ddl{idof,2});
  Sim=angsim.(ddl{idof,1}).(ddl{idof,2});
  nFr=length(Ref);
  
  iart=find(strcmp(ddl{idof,1},{model.RangeOfMotion.Name}'));
  jdof=find(strcmp(ddl{idof,2},{model.RangeOfMotion(iart).Dof.Name}'));
  Rom=model.RangeOfMotion(iart).Dof(jdof).RoM;
  
  SimTmp=Sim;
  SimTmp(find(abs(Ref-Rom(1))<1e-2))=Rom(1)-10;
  SimTmp(find(abs(Ref-Rom(2))<1e-2))=Rom(2)+10;
  ideq=find(abs(Ref-SimTmp)<1e-3)';
  if ~isempty(ideq) & length(ideq)>1,
%     figure; plot([Ref Sim],'-+'); hold on
    startFr=ideq(1);
    endFr=NaN;
    
    for ifr=2:length(ideq),
      if ideq(ifr)==ideq(ifr-1)+1,
        endFr=ideq(ifr);
      elseif ~isnan(endFr),
        if startFr~=1 & endFr~=nFr,
          Sim(startFr:endFr)=...
            interp1([startFr-1 endFr+1],[Sim(startFr-1) Sim(endFr+1)],startFr:endFr);
        elseif startFr==1,
          Sim(startFr:endFr)=repmat(Sim(endFr+1),endFr-startFr+1,1);
        elseif endFr==nFr,
          Sim(startFr:endFr)=repmat(Sim(startFr-1),endFr-startFr+1,1);
        end,
        
        endFr=NaN; startFr=ideq(ifr);
      else,
        startFr=ideq(ifr);
      end,
    end, %ifr
    if ~isnan(endFr),
      if startFr~=1 & endFr~=nFr,
        Sim(startFr:endFr)=...
          interp1([startFr-1 endFr+1],[Sim(startFr-1) Sim(endFr+1)],startFr:endFr);
      elseif startFr==1 & endFr==nFr,
      elseif startFr==1,
        Sim(startFr:endFr)=repmat(Sim(endFr+1),endFr-startFr+1,1);
      elseif endFr==nFr,
        Sim(startFr:endFr)=repmat(Sim(startFr-1),endFr-startFr+1,1);
      end,
    end,
    angsim.(ddl{idof,1}).(ddl{idof,2})=Sim;
%     plot(Sim,'r-+'); title([ddl{idof,1} ' ' ddl{idof,2}])
  end, %if
end, %idof

return
