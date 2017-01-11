function [ang,nf]=load_mvt(varargin);
% [ang,nf]=load_mvt(model,[nf])
% utilisée pour différencier les différents modèles cinématiques
% + pour avoir une interface de sélection d'un fichier si le nom du fichier
% n'est pas spécifié

%   Gilles Monnier, Altran pour Renault
%   Adrien CHAMEROY, Frédéric RENARD, Altran pour Renault
%   Implementation:
%       Matlab v6.5 r13
%   Toolboxes:
%       general
%		Dépendance externe:
%				(pour ramsis : loadRmr) - 08/10/04
%   Historique des revisions majeures:
%       Rev 1.0 06/04/2005 : creation
%       Rev 1.1 18/04/2005 : modification pour spécifier éventuellement 
%       un répertoire de début (ACH)
%       Rev_1.2_24/06/2005 : modification de 2 exist() avec un isDirChk()
%       (nouvelle sous-fonction) pour la compilation (FRE)

model=varargin{1}; % sélection de la structure model

ext=['*' model.filemngt.mvt.ext]; % ext=.rmr

if nargin>1 & isDirChk(varargin{2}),
    LoadSavePath=varargin{2};
    [filename,pathname] = uigetfile(ext,...
      'Select the Movement file',LoadSavePath);
    if isequal([filename,pathname],[0,0]),
      ang=struct([]); nf=LoadSavePath; return,
    else, nf = fullfile(pathname,filename);
    end,
    
elseif nargin>1 & exist(varargin{2})>0,
    nf=varargin{2};
    
else,
    if nargin<2, mess='Select the Movement file'; else, mess=[varargin{2} ' does not exist, select the Movement file:']; end,
    LoadSavePath=[cd '\'];
    [filename,pathname] = uigetfile(ext,...
      mess);
    if isequal([filename,pathname],[0,0]),
      ang=struct([]); nf=LoadSavePath; return,
    else,
      nf = fullfile(pathname,filename);
    end,
end,
    

switch lower(model.name),
  case 'ramsis', ang = feval( model.filemngt.mvt.function , nf , 'structVal' , 'interp');
  case 'piper', ang = feval( model.filemngt.mvt.function , nf , 'structVal' , 'interp');
  otherwise, ang = feval( model.filemngt.mvt.function , model , nf );
end,

return,
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
function flag=isDirChk(string),
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
cdsave=cd;
try,    cd(string), flag=true; cd(cdsave);
catch,  flag=false; end,
return,
