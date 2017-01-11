function [dim,nf]=load_dim(varargin);
% [dim,nf]=load_dim(model,[nf])
% utilisée pour différencier les différents modèles cinématiques
% + pour avoir une interface de sélection d'un fichier si le nom du fichier
% n'est pas spécifié

%   Gilles Monnier, INRETS, Altran pour Renault
%   Adrien CHAMEROY, Frédéric RENARD, Altran pour Renault
%   Implementation:
%       Matlab v6.5 r13
%   Toolboxes:
%       general
%		Dépendance externe:
% 			model.filemngt.dim.function
%				(pour ramsis : compute_ramsis_dim) - 08/10/04
%   Historique des revisions majeures:
%       Rev 1.0 29/07/2004 : creation
%       Rev 1.1 18/04/2005 : modification pour spécifier éventuellement 
%       un répertoire de début (ACH)
%       Rev_1.2_24/06/2005 : modification de 2 exist() avec un isDirChk()
%       (nouvelle sous-fonction) pour la compilation (FRE)

model=varargin{1};

ext=['*' model.filemngt.dim.ext];

if nargin>1 & isDirChk(varargin{2}),
    LoadSavePath=varargin{2};
    [filename,pathname] = uigetfile({[ext ';*.' model.name 'Dimensions.xml;*.' model.name 'Dimensions.mat']},...
      'Select the Manikin file',LoadSavePath);
    if isequal([filename,pathname],[0,0]),
      dim=struct([]); nf=LoadSavePath; return,
    else, nf = fullfile(pathname,filename);
    end,
    
elseif nargin>1 & exist(varargin{2})>0,
    nf=varargin{2};
    
else, 
    LoadSavePath=[cd '\'];
    [filename,pathname] = uigetfile({[ext ';*.' model.name 'Dimensions.xml;*.' model.name 'Dimensions.mat']},...
      'Select the Manikin file');
    if isequal([filename,pathname],[0,0]),
      dim=struct([]); nf=LoadSavePath; return,
    else,
      nf = fullfile(pathname,filename);
    end,
end,


[pathstr,name,ext] = fileparts(nf);
switch lower(ext),
    case model.filemngt.dim.ext,
        dim = feval( model.filemngt.dim.function , model , nf );
    case  '.rsp',
        dim = feval( model.filemngt.dim.function , model , nf );
    case '.xml',
        if length(nf)>15 && isequal(nf(end-15:end),'.epopulation.xml'),
            pop=loadEpopulation(nf);
            dim=load_dim(model,fullfile(pathstr,pop.File));
        else dim=loadXml(nf);
        end,
    case '.mat', load(nf);
        if isequal(model.name,'ramsis') && ~isfield(dim,'GACL'),
            dim.GACL=[0 0 0]; dim.GACR=[0 0 0];
        end,
    case '.wrl', dim=loadDimFromVRML(model,nf);
    otherwise, error(['Unknown extension: ' ext]);
end,
dim.loadFileName=nf;

return,
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
function flag=isDirChk(string),
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
cdsave=cd;
try,    cd(string), flag=true; cd(cdsave);
catch,  flag=false; end,
return,
