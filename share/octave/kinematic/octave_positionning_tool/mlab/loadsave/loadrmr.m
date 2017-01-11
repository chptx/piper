function trialRmr    = loadrmr(fichTrialAng, loadValues, optInterp),
%   lit les valeurs stockées dans un fichier RMR (ANIMATION_V1.3) et
%   retourne une structure
%   ex1: trialRmr    = loadrmr(fichTrialAng)
%   ex2: trialRmr    = loadrmr(fichTrialAng,loadValues)
%   loadValues = 'all' (defaut), 'matVal' ou 'structVal'
%   ex3: trialRmr    = loadrmr(fichTrialAng,loadValues,optInterp)
%   optInterp= 'noInterp' (default) ou 'interp'
%
%   Frédéric RENARD, Altran pour Renault, 07/01/2004 - 28/10/2004

%   Implementation:
%       Matlab v6.5 r13
%   Toolboxes:
%       general
%   Historique des revisions majeures:
%       Rev_1.0_07/01/2004 : creation
%       Rev_1.1_16/03/2004 : finalisation RM
%       Rev_1.2_21/06/2004 : remplacement des 'eval' par des acces en champs
%       dynamiques (compatibilite avec le compilateur)
%       Rev_1.3_01/07/2004 : mise à jour pour accepter les fichiers du
%       nouveau format ANIMATION_V1.4 généré par le demonstrateur Real Man
%       Rev_1.4_28/10/2004 : ajout de l'option d'interpolation linéaire
%       Rev_1.5_06/06/2005 : test si le fichier est binaire

trialRmr=struct('virtual','tmp');   trialRmr=rmfield(trialRmr,'virtual');
%
if(nargin<1),   disp('Aide : help loadRmr');   return, end,
if(nargin<2),   loadValues='all';   end,
if(nargin<3),   optInterp='noInterp';   end,
%
switch(loadValues),
    case {'matVal', 'structVal', 'all'},
    otherwise,
        disp(['option loadValues inconnue : ',loadValues,', lecture matrice et structure.']);
        loadValues='all';
end,
switch(optInterp),
    case {'interp', 'noInterp'},
    otherwise,
        disp(['option optInterp inconnue : ',optInterp,', pas d''interpolation.']);
        loadValues='noInterp';
end,

% test existence
if( ~( exist(fichTrialAng,'file')==2 ) ),
    disp(['pb de lecture non-existent : ',fichTrialAng]);
    return,
end,

%test format
fidAng=fopen(fichTrialAng);
if ( fidAng<=0 | feof(fidAng) ),    disp(['pb de formattage : ',fichTrialAng]);    return,  end,
fclose(fidAng);

%lecture fichier
fid = fopen(fichTrialAng, 'r'); str = char(fread(fid)'); fclose(fid);
if ~isequal(str(1:9),'ANIMATION'), trialRmr = loadXml( fichTrialAng ); return, end,

file=textread(fichTrialAng,'%s','delimiter','\n','whitespace','');

curLigne=0;
% decode header
curLigne=curLigne+1;    % curLigne=1
versionInfo = file{curLigne};
%disp(['RMR format version : ',versionInfo]);
switch(versionInfo),
    case{'ANIMATION_V1.3'},        ligneFreq=0;
    case{'ANIMATION_V1.4'},        ligneFreq=3;
    otherwise,
        disp(['pb de version RMR <> ','ANIMATION_V1.3 ou ANIMATION_V1.4']);    return,
end,

% decode et teste les options 
curLigne=curLigne+1;    % curLigne=2
rmrOptions  = sscanf(file{curLigne},'%5i',4)';
test1Opt    = ~isempty( find([20581 20582]          - rmrOptions(1)) ) ;
test2Opt    = ~isempty( find([20601 20602 20603]    - rmrOptions(2)) ) ;
test3Opt    = ~isempty( find([20561 20562]          - rmrOptions(3)) ) ;
test4Opt    = ~isempty( find([21283]                - rmrOptions(4)) ) ;
testAll= (test1Opt & test2Opt & test3Opt & test4Opt);
%
if( ~( test3Opt & test1Opt ) ),    disp(['pb d''options : ',rmrOptions]);    return,   end,

% ligne de frequence dans V1.4
if(ligneFreq~=0),
    curLigne=curLigne+1;    % curLigne=3
end,

% ligne de nombre de frames
curLigne=curLigne+1;    % curLigne=3 ou 4
nFrames = sscanf(file{curLigne},'%i',1);

% stocke fin header
finHeader=curLigne;     % finHeader=3 ou 4

% ligne de nombre de valeurs = 56
curLigne=curLigne+2;    % curLigne=5 ou 6
nVals=sscanf(file{curLigne},'%i',1);

% decode valeurs fixes
if (size(file,1)-finHeader < nVals*nFrames),   disp('pb de formattage / nVals et nFrames');   trialRmr=struct([]);    return, end,
%
%
for iVal=1:nVals,
%     listVals{iVal}=sscanf(file{curLigne+iVal},'%s %*f %*f %*f',1);
%     Changed for Matlab 2010. Should work in older versions
    listVals{iVal}=sscanf(file{curLigne+iVal},'%s',1);
end,

% decode mouvement
tghzT   = zeros(3,nFrames);
angT    = zeros(nVals*3,nFrames);
sLine   = zeros(nFrames,1);
interFrm= zeros(nFrames,1);
%
for iFrame=1:nFrames,
    indFrame    = finHeader + (iFrame-1)*(nVals+4);
    tghzT(:,iFrame) = sscanf(file{indFrame+1},'%f',3);
    linesVals       = [file{indFrame+3:indFrame+2+nVals}];
    angT(:,iFrame)  = sscanf(linesVals,'%*s %f %f %f');
    sLine(iFrame)   = sscanf(file{indFrame+2+nVals+1},'%f',1);
    interFrm(iFrame)    = sscanf(file{indFrame+2+nVals+2},'%i',1);
end,
tghz=tghzT';
ang=angT';

% interpolation frames manquantes
if(isequal(optInterp,'interp')),
    [nFrames,tghz,ang,sLine]=interpRmr(nFrames,tghz,ang,sLine,interFrm);
    interFrm=zeros(nFrames,1);
end,

%creation structure sortie en fonction de l'option loadValues
trialRmr.loadFileName   = fichTrialAng;
trialRmr.loadValues     = loadValues;
trialRmr.versionInfo    = versionInfo;
trialRmr.rmrOptions     = rmrOptions;
trialRmr.nFrames        = nFrames;
%
switch(loadValues), case{'structVal', 'all'},
    trialRmr.GHZ.x=tghz(:,1);
    trialRmr.GHZ.y=tghz(:,2);
    trialRmr.GHZ.z=tghz(:,3);
	%
	for iVal=1:nVals,
        name=listVals{iVal};
        trialRmr.(name).rx=ang(:,(iVal-1)*3+1);
        trialRmr.(name).ry=ang(:,(iVal-1)*3+2);
        trialRmr.(name).rz=ang(:,(iVal-1)*3+3);
	end,
end,

trialRmr.sightLine=sLine;
trialRmr.interFrm=interFrm;
%

trialRmr.matRows=listVals;
% trialRmr.matRows{end+1}='GACR';
% trialRmr.matRows{end+1}='GACL';
trialRmr.frame=[1:nFrames]';
% switch(loadValues),
%   case{'matVal', 'all'},
%     trialRmr.matAng=ang;
%     trialRmr.matGhz=tghz;
%     indGHAR=find(strcmp(trialRmr.matRows,'GHAR'));
%     indGHAL=find(strcmp(trialRmr.matRows,'GHAL'));
%     trialRmr.matAng(:,end+1:end+3)=trialRmr.matAng(:,indGHAR*3-2:indGHAR*3);
%     trialRmr.matAng(:,end+1:end+3)=trialRmr.matAng(:,indGHAL*3-2:indGHAL*3);
%     trialRmr.matAng(:,indGHAR*3-2)=0*trialRmr.matAng(:,indGHAR*3-2);
%     trialRmr.matAng(:,indGHAL*3-2)=0*trialRmr.matAng(:,indGHAL*3-2);
%     trialRmr.matAng(:,end-1:end)=0*trialRmr.matAng(:,end-1:end);    
%     trialRmr.matAng(:,end-4:end-3)=0*trialRmr.matAng(:,end-4:end-3);    
% end,
% 
% switch(loadValues),
%   case{'structVal','all'},
%     trialRmr.GACR=trialRmr.GHAR;
%     trialRmr.GHAR.rx=0*trialRmr.GHAR.rx;
%     trialRmr.GACR.ry=0*trialRmr.GACR.ry;
%     trialRmr.GACR.rz=0*trialRmr.GACR.rz;
% 
%     trialRmr.GACL=trialRmr.GHAL;
%     trialRmr.GHAL.rx=0*trialRmr.GHAL.rx;
%     trialRmr.GACL.ry=0*trialRmr.GACL.ry;
%     trialRmr.GACL.rz=0*trialRmr.GACL.rz;
% end,
% 

return,

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
function    [nFramesI, tghzI, angI, sLineI]= ...
    interpRmr(nFrames, tghz, ang, sLine, interFrm)
% initialisation
nFramesI=0;
for iFrmMot=1:nFrames,  nFramesI=nFramesI+1+interFrm(iFrmMot);  end,
tghzI   =zeros(nFramesI,size(tghz,2));
angI    =zeros(nFramesI,size(ang,2));
sLineI  =zeros(nFramesI,1);

iFrmI=1;
for iFrmMot=1:nFrames,
    %   recopie de la frame standard
    tghzI(iFrmI,:)=tghz(iFrmMot,:);     angI(iFrmI,:)=ang(iFrmMot,:);
    sLineI(iFrmI,:)=sLine(iFrmMot,:);
    iFrmI=iFrmI+1;
    nbIFrm=interFrm(iFrmMot);
    if(nbIFrm>0),   % le nombre de frames a interpoler est non-nul
        if(iFrmMot==nFrames),       % derniere frame => recopie
            tghzI(iFrmI:(iFrmI+nbIFrm-1),:) =ones(nbIFrm,1)*tghz(iFrmMot,:);
            angI(iFrmI:(iFrmI+nbIFrm-1),:)  =ones(nbIFrm,1)*ang(iFrmMot,:);
            sLineI(iFrmI:(iFrmI+nbIFrm-1),:)=ones(nbIFrm,1)*sLine(iFrmMot,:);
        else,       % interpolation lineaire avec frame suivante
            kV=[0:nbIFrm+1]/(nbIFrm+1); kVred=kV(2:end-1)';
            tghzI(iFrmI:(iFrmI+nbIFrm-1),:) ...
                =(1-kVred)*tghz(iFrmMot,:)+kVred*tghz(iFrmMot+1,:);
            angI(iFrmI:(iFrmI+nbIFrm-1),:) ...
                =(1-kVred)*ang(iFrmMot,:)+kVred*ang(iFrmMot+1,:);
            sLineI(iFrmI:(iFrmI+nbIFrm-1),:) ...
                =(1-kVred)*sLine(iFrmMot,:)+kVred*sLine(iFrmMot+1,:);
        end,
        iFrmI=iFrmI+nbIFrm;
    end,
end,

return,
