function angout=DKAdaptation(model,angref,DK);
% angout=DKAdaptation(model,angref,DK);
% 
% modifie les angles référentiels en fonction du tableau de commande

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


if ~isempty(angref),
  angout=angref;
else,
  angout=struct('loadFileName','',...
    'loadValues','structVal','versionInfo','ANIMATION_V1.3',...
    'rmrOptions',[20582 20602 20561 21283],'nFrames',1,...
    'frame',1,'matRows',{fieldnames(model.kinematic)'},'sightLine',500,'interFrm',0);
end,

for ich=1:length(DK),
  Frm=unique([DK(ich).Posture.Frame]);
  post=DK(ich).Posture(1).Posture;
  joints=fieldnames(post);
  for ijt=1:length(joints);
    ddls=fieldnames(post.(joints{ijt}));
    for id=1:length(ddls),
      Est=[]; Ref=[];
      
      for ikf=1:length(Frm),
        if ~isempty(angref),
          tmp=angref.(joints{ijt}).(ddls{id})(Frm(ikf));
          Ref=[Ref tmp 0];
        else, Ref=[Ref 0 0];
        end,
        post=DK(ich).Posture(ikf).Posture;
        Est=[Est post.(joints{ijt}).(ddls{id}) 0];
        
      end, %ikf
      if length(Frm)==1,
        RefSpl=Ref(1);
        EstSpl=Est(1);
      else,
        Frm2=reshape([Frm;Frm],1,[]);
        knots=aptknt(Frm2,3);
        RefSpl=fnval( spapi(knots , Frm2 , Ref) , Frm(1):Frm(end));
        EstSpl=fnval( spapi(knots , Frm2 , Est) , Frm(1):Frm(end));
      end,
      
      if ~isempty(angref),
        angout.(joints{ijt}).(ddls{id})(Frm(1):Frm(end))=...
          reshape(angref.(joints{ijt}).(ddls{id})(Frm(1):Frm(end)),[],1)+...
          (EstSpl(:)-RefSpl(:));
      else,
        angout.(joints{ijt}).(ddls{id})=EstSpl';
      end,
      
    end, % id
  end, % ijt
  %angout=testButees(model,angout);
end, %ich

nFr=length(angout.(joints{ijt}).(ddls{id}));

angout.nFrames=nFr;
angout.frame=[1:nFr]';
angout.sightLine=500*ones(nFr,1);
angout.interFrm=0*ones(nFr,1);

return,
