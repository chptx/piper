function nf=save_mvt(varargin);
% save_mvt(model,ang,[nf])
% utilisée pour différencier les différents modèles cinématiques
% + pour avoir une interface de sélection d'un fichier si le nom du fichier
% n'est pas spécifié

%   Gilles Monnier, Altran pour Renault
%   Implementation:
%       Matlab v6.5 r13
%   Toolboxes:
%       general
%   Historique des revisions majeures:
%       Rev 1.0 15/03/2006 : creation

model=varargin{1};
angrmr=varargin{2};

ext=['*' model.filemngt.mvt.ext];

if nargin>2 & exist(varargin{3})==7,
  LoadSavePath=varargin{3};
  [filename,pathname] = uiputfile(ext,'Define the Movement file',LoadSavePath);
  if isequal([filename,pathname],[0,0]), nf=''; return,
  else, nf = fullfile(pathname,filename);
  end,
elseif nargin>2,% & exist(varargin{3})>0,
  nf=varargin{3};
else,
  [filename,pathname] = uiputfile(ext,'Define the Movement file');
  if isequal([filename,pathname],[0,0]), nf=''; return,
  else, nf = fullfile(pathname,filename);
  end,
end,

if length(nf)<length(ext)-1, nf=[nf ext(2:end)];
elseif ~isequal(nf(end-length(ext)+2:end),ext(2:end)), nf=[nf ext(2:end)];
end,

switch lower(model.name),
  case 'ramsis', feval( model.filemngt.mvt.savefunction , angrmr , nf);
  case 'piper', feval( model.filemngt.mvt.savefunction , angrmr , nf);
  otherwise, feval( model.filemngt.mvt.savefunction , angrmr , nf , model);
end,

return,

