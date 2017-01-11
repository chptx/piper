function    savermr(structRmr, fichOutRmr, saveValues);
%
%   ex: savermr(structRmr, fichOutRmr);
%
%   Frédéric RENARD, Altran pour Renault, 07/01/2004-21/06/2004
%
%   Implementation:
%       Matlab v6.5 r13
%   Toolboxes:
%       general
%   Historique des revisions majeures:
%       Rev1.0_07/01/2004 : creation
%       Rev1.1_21/06/2004 : modification de presentation par le format
%       (esthetique!)
%       Rev1.2_07/06/2005 : prise en compte de vecteurs sightline et
%       interFrm (1,n) et (n,1)

if(nargin<2),   help savermr;   return, end,

if(nargin==2),  saveValues='structVal';   end,
if( isequal(saveValues,'loadValues') ),
    saveValues=structRmr.loadValues;
end,
%
switch(saveValues),
    case {'matVal' 'structVal'},
    otherwise,
        disp(['option non discriminante : ',saveValues,' => enregistrement de la matrice.']);
        saveValues='matVal';
end,

% dans le cas de saveValues='structVal', recopie de la structure vers la
% matrice
if isfield(structRmr,'GACR'),
structRmr.GHAR.rx=structRmr.GACR.rx;
structRmr.GHAL.rx=structRmr.GACL.rx;
structRmr=rmfield(structRmr,'GACR');
structRmr=rmfield(structRmr,'GACL');
if isfield(structRmr,'matRows'),
  structRmr.matRows(find(strcmp(structRmr.matRows,'GACR')))=[];
  structRmr.matRows(find(strcmp(structRmr.matRows,'GACL')))=[];
end,
end,
if(isequal(saveValues,'structVal')),    structRmr=copyStruct2Mat(structRmr);    end,

fid=fopen(fichOutRmr,'w');
if(fid<=0), disp(['pb d ecriture du fichier :',fichOutRmr]), return, end,

fprintf(fid,'%s\r\n',structRmr.versionInfo);
fprintf(fid,'%i ',structRmr.rmrOptions);   fprintf(fid,'\r\n');
fprintf(fid,'%i\r\n',structRmr.nFrames);
%
if(~isequal( structRmr.nFrames,size(structRmr.matAng,1),size(structRmr.matGhz,1), ...
        length(structRmr.sightLine),length(structRmr.interFrm) ) ),
    disp(['pb de nombres de frames non coherents dans la structure']);
    fclose(fid);
    return,
end,

nVals=length(structRmr.matRows);
for iFrame=1:structRmr.nFrames,
    fprintf(fid,'%7.2f ',structRmr.matGhz(iFrame,:)); fprintf(fid,'\r\n');
    fprintf(fid,'%i\r\n', nVals);
    for iVal=1:nVals,
        fprintf(fid,'%-4s',structRmr.matRows{iVal});
        fprintf(fid,' %7.2f',structRmr.matAng(iFrame,[1:3]+(iVal-1)*3));
        fprintf(fid,'\r\n');
    end,
    fprintf(fid,'%7.2f\r\n',structRmr.sightLine(iFrame));
    fprintf(fid,'%i\r\n',structRmr.interFrm(iFrame));
end,

fclose(fid);

return,

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
function structOut=copyStruct2Mat(structIn),
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
structOut=structIn;

structOut.matGhz(:,1)=structIn.GHZ.x;
structOut.matGhz(:,2)=structIn.GHZ.y;
structOut.matGhz(:,3)=structIn.GHZ.z;

nVals=length(structOut.matRows);
for iVal=1:nVals,
    nameVal=structOut.matRows{iVal};
    structOut.matAng(:,1+(iVal-1)*3)=structIn.(nameVal).rx;
    structOut.matAng(:,2+(iVal-1)*3)=structIn.(nameVal).ry;
    structOut.matAng(:,3+(iVal-1)*3)=structIn.(nameVal).rz;
end,

return,
