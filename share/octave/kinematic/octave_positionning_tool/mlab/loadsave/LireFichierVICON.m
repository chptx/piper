function [Mrk,Cpt,Emg]=LireFichierVICON(f)

% Auteur : Gilles Monnier - 12/2008
% Modifications : Romain Pannetier - 03/2009
%                 X. Wang - 15/10/2010
% Lecture d'un fichier VICON comprenant les données (marqueurs, capteurs)
% d'un sujet et réorganisation de données.
% Usage :
% [Mrk,Cpt,Anl]=LireFichierVICON(f)
% Mkr = Marqueurs VICON
% Cpt = Capteurs de forces (plateformes, jauge, ...)
% Emg = Autres données analogiques comme EMG, ...
% Format données en sortie : 
%	Mkr(i).MarkerName (ou Cpt(i).Name) : nom du marqueur (ou du capteur)
%	Mkr(i).Target : coordonnées x, y et z du marqueur
%	Cpt(i).Forces : forces en x , y et z enregistrées par le capteur
%	Cpt(i).Moments : moments en x , y et z enregistrées par le capteur
% La fonction appelle ReadCsvSection



% Lecture des données
fid=fopen(f)
str=textscan(fid,'%s','delimiter','\n')
fclose(fid);
str=str{1};

% Identification de toutes les sections
idl_Mrk=find(strcmp('TRAJECTORIES',str));
idl_Anl=find(strcmp('ANALOG',str));

if ~isempty(idl_Anl),
  idl_Mrk(2)=idl_Anl-1;
  idl_Anl(2)=length(str);
else
  idl_Mrk(2)=length(str);
end

% Lecture des sections
Mrk=ReadCsvSection(str(idl_Mrk(1):idl_Mrk(2)));
nFr=length(Mrk(1).Values(1).Value);
if nargout>1,
    Anl=ReadCsvSection(str(idl_Anl(1):idl_Anl(2)),nFr);
end

% Modification pour correspondre aux spec.
%Mrk.MarkerName=deal(Mrk.dataName);
for i=1:length(Mrk)
    Mrk(i).Name=Mrk(i).dataName;
    Mrk(i).Data = [Mrk(i).Values(1).Value Mrk(i).Values(2).Value Mrk(i).Values(3).Value];
end
Mrk=rmfield(Mrk,{'dataName' 'Values'});

if nargout>1,
  iCpt=1;
  idFx=find(strcmp({Anl.dataName}',['Fx' num2str(iCpt)]));
  
  while ~isempty(idFx),
    Cpt(iCpt) = struct(...
      'Name',['PF' num2str(iCpt)],...
      'Forces',[Anl(idFx).Values.Value Anl(idFx+1).Values.Value Anl(idFx+2).Values.Value],...
      'Moments',[Anl(idFx+3).Values.Value Anl(idFx+4).Values.Value Anl(idFx+5).Values.Value]);
    
    iCpt=iCpt+1;
    idFx=find(strcmp({Anl.dataName}',['Fx' num2str(iCpt)]));
  end 
  
end

if nargout>2,
  Emg=Anl((iCpt-1)*6+2:end);
  for i=1:length(Emg)
      Emg(i).Name=Emg(i).dataName;
      Emg(i).Data=Emg(i).Values.Value;
  end
  Emg=rmfield(Emg,{'dataName' 'Values'});
end

return
