function perc=...
  CalcPerc(model,dim,posture,IK,dofs,Jp,DxTgt,iPr,ifr,KTErr);
% 
% calcul le pourcentage effectivement déplacé

%   Gilles Monnier, Altran pour Renault
%
%   Implementation:
%       Matlab v6.5 r13
%   Toolboxes:
%       general
%   Dépendances externes:
%     
%   Historique des revisions majeures:
%     Rev 1.0 30/03/2006 : creation


% preparation du test sur la priorité en cours : P0 et P0Pr
[P0,TolErr]=EvalEffDist2Tgt(model,dim,posture,IK,iPr,ifr);
P0Pr=[]; TolErrPr=[];
for jPr=1:iPr-1,
  [PTmp,TolTmp]=EvalEffDist2Tgt(model,dim,posture,IK,jPr,ifr);
  P0Pr=[P0Pr ; PTmp]; TolErrPr=[TolErrPr ; TolTmp];
end, %jPr

% preparation du test sur les relations avec les objets: D0 et D0Pr
[D0,TolObj]=EvalObjectDistance(model,dim,posture,IK,iPr);
D0Pr=[]; TolObjPr=[];
for jPr=1:iPr-1,
  [DTmp,TolTmp]=EvalObjectDistance(model,dim,posture,IK,jPr);
  D0Pr=[D0Pr ; DTmp]; TolObjPr=[TolObjPr ; TolTmp];
end, %jPr

DP0=[P0 ; D0]; DP0Pr=[P0Pr ; D0Pr];
DPTolErr=[TolErr ; TolObj]; DPTolErrPr=[TolErrPr ; TolObjPr];

%%%%%%%%%%%%%% calcul du perc    %%%%%%%%%%%%%%%%%%%%
DxMax=DxTgt;
  posture=applyDteta(posture,dofs,Jp*DxMax);
  
  % test sur la priorité en cours: P1 et P1Pr
  P1=EvalEffDist2Tgt(model,dim,posture,IK,iPr,ifr);
  P1Pr=[];
  for jPr=1:iPr-1,
    PTmp=EvalEffDist2Tgt(model,dim,posture,IK,jPr,ifr);
    P1Pr=[P1Pr ; PTmp];
  end, %jPr
  
  % test sur les relations avec les objets: D1 et D1Pr
  D1=EvalObjectDistance(model,dim,posture,IK,iPr);
  D1Pr=[];
  for jPr=1:iPr-1,
    DTmp=EvalObjectDistance(model,dim,posture,IK,jPr);
    D1Pr=[D1Pr ; DTmp];
  end, %jPr
  
  DP1=[P1 ; D1]; DP1Pr=[P1Pr ; D1Pr];
  

%evaluation de quel % est effectivement réalisé
DxMax(find(DxMax==0))=1e-15;
perc=(DP1-DP0)./DxMax;

return,