function [nFrames,outTrj]=csv2Trajectory(model,dim,CaptTrajFile,freq)
% [nFrames,outTrj]=csv2Trajectory(model,dim,CaptTrajFile,freq);
% 
% conversion d'un fichier csv ou tsv en un fichier trajectory.xml
% et renvoie le nombre de frame contenu dans le fichier

%   Gilles Monnier, INRETS, Altran pour Renault
%
%   Implementation:
%       Matlab v6.5 r13
%   Toolboxes:
%       general
%   Dépendances externes:
%     loadXml, saveXml
%     loadCsvTrj, loadTsvTrj
%     exp2eff
%   Historique des revisions majeures:
%     Rev 1.0 18/01/2005 : creation



% fprintf(1,'\nLecture fichier sujet \n');
% [pathstr,name,ext] = fileparts(ManikinFile);
% switch lower(ext),
% 	case '.exp', expData=loadExp(ManikinFile);
% 	case '.xml', expData=loadXml(ManikinFile);
% end,

[pathstr,name,ext] = fileparts(CaptTrajFile);
% fprintf(1,'Lecture trajectoires\n');
switch lower(ext),
  case '.csv',
    trj=loadCsvTrj(CaptTrajFile);
  case '.tsv',
    trj=loadTsvTrj(CaptTrajFile);
  case '.c3d',
    trj=loadc3d(CaptTrajFile); trj=rmfield(trj,'FrameRate');
  otherwise, error(['No such extension known for trajectory file:' ext]);
end,

% prise en compte de la frequence
if freq~=1,
	const=fieldnames(trj);
	for ic=1:length(const),
    if ~isstruct(trj.(const{ic})), continue, end,
		cc=fieldnames(trj.(const{ic}));
		for icc=1:length(cc),
			trj.(const{ic}).(cc{icc})=trj.(const{ic}).(cc{icc})(1:freq:end);
		end, %icc
	end, %ic
end,

Effs=dim.Marker;
% Effs=exp2eff(model,expData);

outTrj=struct('EndEffector',{},'Target',{});
for ie=1:length(Effs),
  if isfield(trj,Effs(ie).Name),
    outTrj(end+1)=struct('EndEffector',Effs(ie),'Target',trj.(Effs(ie).Name));
  end,
end,

%Modification pour pouvoir visualiser les trajectoires des points non
%declarés dans dim 



%Modif GB & BC
%2008-02-20
%->but garder les marqueurs objets pour les afficher
MrkObjets=struct('Name',{},'Target',{});
const=fieldnames(trj);
for ic=1:length(const)-1;
     if isempty(strmatch(const{ic},{Effs.Name}))
         MrkObjets(end+1)=struct('Name',const{ic},'Target',trj.(const{ic}));
     end
end,        
%fin modif

joints=fieldnames(model.kinematic);
for ijt=1:length(joints),
	if isfield(trj,lower(joints{ijt})),
		J=model.kinematic.(joints{ijt});
		outTrj(end+1)=struct(...
			'EndEffector',struct('Type','Joint',...
									         'Name',joints{ijt},...
									         'kinematic',struct('perm1',J.perm1,...
											                        'offset',J.offset,...
																					  	'rotation',J.rotation,...
																					  	'perm2',J.perm2)...
											     ),...
			'Target',trj.(lower(joints{ijt})));
	end,
end, %ijt

if isfield(model,'remarkable')&&~isempty(model.remarkable)
    rems=fieldnames(model.remarkable);
    for irem=1:length(rems),
      if isfield(trj,lower(rems{irem})),
        R=model.remarkable.(rems{irem});
        outTrj(end+1)=struct(...
          'EndEffector',struct('Type','Remarkable','Name',rems{irem}),...
          'Target',trj.(lower(rems{irem})));
      end,
    end, %irem
end

F=fieldnames(outTrj(1).Target);
nFrames=length(outTrj(1).Target.(F{1}));

outTrj=struct('Version',2.0,'Trajectory',outTrj,'MrkObjets',MrkObjets);

% pathstr=fileparts(OutTrajFile);
% if exist(pathstr)~=7, mkFullDir(OutTrajFile); end,

% saveXml(outTrj,OutTrajFile,'','%9.3f');

return,

