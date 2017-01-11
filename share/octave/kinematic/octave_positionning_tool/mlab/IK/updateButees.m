function model=updateButees(model,angref);
% model=updateButees(model,angref);
% 
% met à jour les butées du modèle avec les angles contenus dans le
% mouvement référentiel
% 

%   Gilles Monnier, Altran pour Renault
%   Implementation:
%       Matlab v6.5 r13
%   Toolboxes:
%       general
%		Dépendances externes:
%   Historique des revisions majeures:
%       Rev_1.0_26/04/2006 : creation

jts={model.RangeOfMotion.Name}';

for ijt=1:length(jts),
  if isfield(angref,jts{ijt}),
    for idof=1:length(model.RangeOfMotion(ijt).Dof),
      ddl=model.RangeOfMotion(ijt).Dof(idof).Name;
      if model.RangeOfMotion(ijt).Dof(idof).RoM(1)>min(angref.(jts{ijt}).(ddl)),
        model.RangeOfMotion(ijt).Dof(idof).RoM(1)=min(angref.(jts{ijt}).(ddl));
      end,
      if model.RangeOfMotion(ijt).Dof(idof).RoM(2)<max(angref.(jts{ijt}).(ddl)),
        model.RangeOfMotion(ijt).Dof(idof).RoM(2)=max(angref.(jts{ijt}).(ddl));
      end,
    end, %idof
  end,
end, %ijt


return,
