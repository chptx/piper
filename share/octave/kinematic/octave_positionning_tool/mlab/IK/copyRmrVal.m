function rmrOut=copyRmrVal(rmrIn,copyValues),
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%   modifie le format d'une structure de fichier RMR, par des options
%   d'en-tete et/ou d'ordre d'angles
%   ex2: structOut    = setFormatRmr(structIn,'genre','male')
%
%   Frédéric RENARD, Altran pour Renault, 07/12/2004 - 14/03/2005

%   Implementation:
%       Matlab v6.5 r13
%   Toolboxes:
%       general
%   Historique des revisions majeures:
%       Rev_1.0_07/12/2004 : creation
%       Rev_1.1_14/03/2005 : adaptation pour la recopie struct2Mat sans
%       matRows, en vue de l'utilisation dans setFormatRmr.m
%       Rev_1.2_07/06/2005 : indépendance de l'ordre dans lesquels sont
%       codés les donnée (1,n) ou (n,1)

switch(copyValues),
    case 'matVal',
        rmrOut=copyRmrMat2Struct(rmrIn);
    case 'structVal',
        rmrOut=copyRmrStruct2Mat(rmrIn);
    otherwise,
        disp([mfilename,' : option ''copyVal'' inconnue :',copyValues]);
end,

return,

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
function structOut=copyRmrMat2Struct(structIn),
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
structOut=structIn;

if isfield(structIn,'matGhz'),
  structOut.GHZ.x=structIn.matGhz(:,1);
  structOut.GHZ.y=structIn.matGhz(:,2);
  structOut.GHZ.z=structIn.matGhz(:,3);
% elseif isfield(structIn,'matOrig'),
else,
  % identification de la racine
  joints=fieldnames(structIn); root='';
  for ijt=1:length(joints),
    if isfield(structIn.(joints{ijt}),'x'), root=joints{ijt}; break, end,
  end, %ijt
  if isempty(root), error('No root detected'); end,
  
  structOut.(root).x=structIn.matOrig(:,1);
  structOut.(root).y=structIn.matOrig(:,2);
  structOut.(root).z=structIn.matOrig(:,3);
end,

nVals=length(structOut.matRows);
for iVal=1:nVals,
    nameVal=structOut.matRows{iVal};
    structOut.(nameVal).rx=structIn.matAng(:,1+(iVal-1)*3);
    structOut.(nameVal).ry=structIn.matAng(:,2+(iVal-1)*3);
    structOut.(nameVal).rz=structIn.matAng(:,3+(iVal-1)*3);
end,

return,

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
function structOut=copyRmrStruct2Mat(structIn),
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
structOut=structIn;

if isfield(structIn,'GHZ'),
%   structOut.matGhz=[structIn.GHZ.x(:) structIn.GHZ.y(:) structIn.GHZ.z(:)];
  structOut.matGhz(:,1)=structIn.GHZ.x(:);
  structOut.matGhz(:,2)=structIn.GHZ.y(:);
  structOut.matGhz(:,3)=structIn.GHZ.z(:);
  nFrm=size(structOut.matGhz,1);
% elseif isfield(structIn,'ORIG'),
else,
  % identification de la racine
  joints=fieldnames(structIn); root='';
  for ijt=1:length(joints),
    if isfield(structIn.(joints{ijt}),'x'), root=joints{ijt}; break, end,
  end, %ijt
  if isempty(root), error('No root detected'); end,
  
  structOut.matOrig(:,1)=structIn.(root).x(:);
  structOut.matOrig(:,2)=structIn.(root).y(:);
  structOut.matOrig(:,3)=structIn.(root).z(:);
  nFrm=size(structOut.matOrig,1);
end,

fields=fieldnames(structOut);

rows={};
angs=zeros(nFrm,0);
for iFld=1:length(fields),
    try,
        curFld=fields{iFld};
        rx=structOut.(curFld).rx;
        ry=structOut.(curFld).ry;
        rz=structOut.(curFld).rz;
        rows{end+1}= curFld;
        angs(:,[end+1 end+2 end+3])=[rx(:) ry(:) rz(:)];
    end,
end,
structOut.matRows=rows;
structOut.matAng=angs;

return,
