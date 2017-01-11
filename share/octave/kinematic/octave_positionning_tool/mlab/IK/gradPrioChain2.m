function [Jtot,Dx,TolError,W]=gradPrioChain2(model,dim,posture,Cnt,dofs,ifr)
% [Jtot,Dx,TolError,W]=gradPrioChain2(model,dim,posture,Cnt,dofs,ifr);
% 
% calcule la matrice Jacobienne associee a un ensemble d'effecteur ainsi
% que le déplacement Dx à effectuer

%   Gilles Monnier, Altran pour Renault
%   Implementation:
%       Matlab v6.5 r13
%   Toolboxes:
%       general
%		Dépendances externes:
%			gradPost2
%   Historique des revisions majeures:
%       Rev 1.0 16/12/2004 : creation
%       Rev 2.0 18/01/2005 : plusieurs effecteurs sont évalués à la fois
%       dans gradPost2


Jtot=[]; Dx=[]; TolError=[]; W=[];

if isempty(Cnt), return, end,
eff={Cnt.EndEffector};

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

[J,P]=gradPost2(model,dim,posture,eff,dofs,Tgt);

for iee=1:length(Cnt),
  Tgt=fieldnames(Cnt(iee).Target);
  
  for iT=1:length(Tgt),
    tgt=Cnt(iee).Target.(Tgt{iT});
    if ~isnumeric(tgt),
      Dx=[Dx ; 0];
      tmp=[J.(Tgt{iT})];
      Jtot=[Jtot ; tmp(iee,:)];
      TolError=[TolError ; Cnt(iee).TolError];
      W=[W ; Cnt(iee).Weight];
    elseif ~isnan(tgt(ifr)),
      Dx=[Dx ; tgt(ifr)-P(iee).(Tgt{iT})];
      tmp=[J.(Tgt{iT})];
      Jtot=[Jtot ; tmp(iee,:)];
      TolError=[TolError ; Cnt(iee).TolError];
      W=[W ; Cnt(iee).Weight];
    end,
  end,
end,%iee

% W=W/max(W); Dx=Dx.*W;

%if isempty(Jtot), Jtot=zeros(1,length(dofs)); end,

return,