function data=ReadCsvSection(strS,nFrTrj,SFrames)

% Programme de lecture de fichiers CSV.
% Auteur : Gilles Monnier
% Ce programme permet de lire les données d'un fichier csv sur une section
% définie par l'uitilisateur.
% Usage :
% data=ReadCsvSection(strS,[nFrTrj],[SFrames])
% data : données lues
% strS : section de lecture (définie par l'utilisateur)
% nFrTrj : nombre de frames de la section à garder (permet de ne pas
% conserver des sub-frames potentiels)
% SFrames: ratio entre la frequence d'acquisition analogoqie et celle de
% vicon. La valeur par défaut est 10.
%

% Modifié Th. Robert (07/05/2010) pour supprimer les lignes blanches dans fichiers csv
% Modifié par X Wang (29/09/2010) pour imposer le ratio entre la fréquence
% analogique et celle des trajectoires
%


if nargin<3
    SFrames=1; %Pour DHErgo, les données analogiques sont entregistrés à 1000 Hz contre 100 Hz pour les trajectoires
end

% on recupere les noms
DataName=textscan(strS{3}, '%s','delimiter',',',...
  'MultipleDelimsAsOne',1);
DataName=DataName{1};
% traitement pour supprimer les : et tout ce qu'il y a avant
for iN=1:length(DataName),
  DataName{iN}(1:findstr(DataName{iN},':'))='';
end, %iN
nD=length(DataName);

% identification des champs à remplir
Nini=0; while strS{3}(Nini+1)==',' Nini=Nini+1; end, %while
FieldName=textscan(strS{4}, '%s','delimiter',',',...
  'MultipleDelimsAsOne',1);
FieldName=FieldName{1}(Nini+1:end);
nFi=length(FieldName);
nFi=nFi/nD;
FieldName=FieldName(1:nFi);

%nFr=length(strS(5:end-1));
nFr=length(strS(5:end));
test_width=textscan(strS{5}, '%f','delimiter',',');
DataValue=zeros(nFr,size(test_width{1},1));%prealocating memory for DataValue
iFractual=0;
for ifr=1:nFr,
    if ~strcmp(strS{4+ifr},'')
        iFractual=iFractual+1;
        DataValue1=textscan(strS{4+ifr}, '%f','delimiter',',',...
            'emptyValue', NaN);
        DataValue(iFractual,:)=DataValue1{1}';
    end
end,
DataValue=DataValue(1:iFractual,:);
% on ne garde que les frames et non les sub-frames
if nargin<2, nFrTrj=DataValue(end,1)-DataValue(1,1)+1; end,

if nFrTrj~=nFr,
%   SFrames=nFr/nFrTrj;
%   DataValue=DataValue(1:SFrames:end,:);
%   if nFr/nFrTrj~=SFrames
%       disp('Attention: problème de synthronisation entre les données analogiques et vicon');
%   end
  DataValue=DataValue(1:SFrames:nFrTrj*SFrames,:);
  nFr=nFrTrj;
end,

V(nFi)=struct('dim','X','Value',zeros(nFr,1));
data(nD)=struct(...
  'dataName','',...
  'Values',V);

for iD=1:nD,
  data(iD).dataName=DataName{iD};
  for iFi=1:nFi,
    data(iD).Values(iFi).dim=FieldName{iFi};
    data(iD).Values(iFi).Value=DataValue(:,(iD-1)*nFi+iFi+Nini);
  end, %iFi
end, %iD

return,