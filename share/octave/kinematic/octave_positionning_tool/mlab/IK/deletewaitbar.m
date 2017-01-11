function deletewaitbar(h,evd)
% deletewaitbar(h,evd)
% 
% ferme la fenetre dans laquelle on a cliqué

%   Gilles Monnier, Altran pour Renault
%
%   Implementation:
%       Matlab v6.5 r13
%   Toolboxes:
%       general
%   Dépendances externes:
%   Historique des revisions majeures:
%     Rev 1.0 20/02/2006 : creation

try, delete(get(h,'parent')), % cas ou on appui sur le bouton
catch, delete(h); % cas ou on appui sur la croix
end,
