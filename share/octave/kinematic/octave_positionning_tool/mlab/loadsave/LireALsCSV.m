function [ALs,Cpt,Emg]=LireALsCSV(f)


% Lecture d'un fichier de ALs en CSV
% d'un sujet et réorganisation de données.
% Usage :
% [Als,Cpt,Anl]=LireFichierVICON(f)
% ALs = Marqueurs VICON

% Format données en sortie : 
%	ALs(i).Name (ou Cpt(i).Name) : nom du Anatomical landmarks (ou du capteur)
%	ALs(i).Data : coordonnées x, y et z du Als
% AUthor: Peng Junfeng
% Date: 2013.02.07



% Lecture des données
fid=fopen(f);
str=textscan(fid,'%s','delimiter','\n');
fclose(fid);
str=str{1};

% Identification de toutes les sections
idl_ALs=find(strcmp('TRAJECTORIES',str));
idl_Anl=find(strcmp('ANALOG',str));

if ~isempty(idl_Anl),
  idl_ALs(2)=idl_Anl-1;
  idl_Anl(2)=length(str);
else
  idl_ALs(2)=length(str);
end

% Lecture des sections
ALs=ReadCsvSection(str(idl_ALs(1):idl_ALs(2)));
nFr=length(ALs(1).Values(1).Value);
if nargout>1,
    Anl=ReadCsvSection(str(idl_Anl(1):idl_Anl(2)),nFr);
end

% Modification pour correspondre aux spec.
%ALs.MarkerName=deal(ALs.dataName);
for i=1:length(ALs)
    ALs(i).Name=ALs(i).dataName;
    ALs(i).Data = [ALs(i).Values(1).Value ALs(i).Values(2).Value ALs(i).Values(3).Value];
end
ALs=rmfield(ALs,{'dataName' 'Values'});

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
