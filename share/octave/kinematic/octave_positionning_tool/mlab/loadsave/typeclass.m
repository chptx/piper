function C = typeclass(V)
% handled classes are
%  char, numeric, complex, struct, sparse, cell, logical
% not handled yet are:
%  function_handle, single, intxx, uintxx, java objects

%   Gilles Monnier, INRETS, 29/07/2004
%   Implementation:
%       Matlab v6.5 r13
%   Toolboxes:
%       general
%		Dépendance externe:
% 			Aucune
%   Historique des revisions majeures:
%       Rev 1.0 29/07/2004 : creation


if ischar(V) C = 'char'; return; end

if isstruct(V) C = 'struct'; return; end

if iscell(V) C = 'cell'; return; end

if isnumeric(V)
  if issparse(V) C = 'sparse'; return; end
  if isreal(V) C = 'double'; return
  else C = 'complex'; return
  end
end

if islogical(V) C = 'boolean'; return; end
warning('class not handled by the function');