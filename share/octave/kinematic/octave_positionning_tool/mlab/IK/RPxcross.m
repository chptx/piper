function c = RPxcross(a,b,dim);
% c = RPxcross(a,b,dim);
% 
% renvoie le produit vectoriel sans faire de test

%   Gilles Monnier, Altran pour Renault
%   Implementation:
%       Matlab v6.5 r13
%   Toolboxes:
%       general
%   Historique des revisions majeures:
%       Rev 1.0 30/03/2006 : creation



% Calculate cross product
c = [a(2,:).*b(3,:)-a(3,:).*b(2,:)
     a(3,:).*b(1,:)-a(1,:).*b(3,:)
     a(1,:).*b(2,:)-a(2,:).*b(1,:)];

