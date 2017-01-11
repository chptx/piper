function [P0,TolErr]=EvalEffDist2Tgt(model,dim,posture,IK,iPr,ifr),
% [P0,TolErr]=EvalEffDist2Tgt(model,dim,posture,IK,iPr,ifr),
% 
% 

%   Gilles Monnier, Altran pour Renault
%
%   Implementation:
%       Matlab v6.5 r13
%   Toolboxes:
%       general
%   Dependance externes:
%   Historique des revisions majeures:
%     v1.0 : creation, 18/10/2005

P0=[]; TolErr=[];

if isfield(IK.Priority,'Constraint'),
  Cnt=IK.Priority(iPr).Constraint;
  if isempty(Cnt), return, end,
  eff={Cnt.EndEffector};
  Tgt={};
  for iee=1:length(Cnt),
    Dims=fieldnames(Cnt(iee).Target);
    for id=1:length(Dims),
    if isnumeric(Cnt(iee).Target.(Dims{id})),
      Tgt{iee}.(Dims{id})=Cnt(iee).Target.(Dims{id})(ifr);
    else,
      Tgt{iee}.(Dims{id})=0;
    end,
    end,
  end,
  [ref_joint,joints]=getRefJoint2(model,eff);
  rep=reconst_mvt(model,dim,posture,joints);
  Pini=reconst_eff(model,dim,posture,rep,eff,'',Tgt);
  for ic=1:length(Cnt),
    dims=fieldnames(Cnt(ic).Target);
    for id=1:length(dims),
      if ~isnumeric(Cnt(ic).Target.(dims{id})), continue, end
      if ~isnan(Cnt(ic).Target.(dims{id})(ifr)),
        P0(end+1,1)=Pini(ic).(dims{id});
        TolErr(end+1,1)=Cnt(ic).TolError;
      end, %if isnan
    end, %id
  end, %ic
end,

return,