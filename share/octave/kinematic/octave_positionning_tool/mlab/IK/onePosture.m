function posture=onePosture(angrmr,ifr);
% posture=onePosture(angrmr,ifr);
% 
% returns only the posture of the ifr frame to the posture variable

%   Gilles Monnier, INRETS
%   Implementation:
%       Matlab v6.5 r13
%   Toolboxes:
%       general
%		Dépendance externe:
% 			aucune
%   Historique des revisions majeures:
%       Rev 1.0 03/08/2004 : creation


if(nargin<2),   help onePosture;   return, end,

posture=struct('loadFileName',angrmr.loadFileName,...
	'loadValues',angrmr.loadValues,'versionInfo',angrmr.versionInfo,...
	'rmrOptions',angrmr.rmrOptions,'nFrames',length(ifr),...
	'frame',ifr);

if isfield(angrmr,'matRows'), posture.matRows=angrmr.matRows; end,
if isfield(angrmr,'sightLine'), posture.sightLine=angrmr.sightLine(ifr); end,
if isfield(angrmr,'interFrm'), posture.interFrm=angrmr.interFrm(ifr); end,

% si loadValues='matVal', matAng et matGhz
if strcmp(angrmr.loadValues,'matVal') | strcmp(angrmr.loadValues,'all')
	posture.matAng=angrmr.matAng(ifr,:);
	posture.matGhz=angrmr.matGhz(ifr,:);
end
% si loadValues='structVal', tous les joints
if strcmp(angrmr.loadValues,'structVal') | strcmp(angrmr.loadValues,'all')
	angFields=sort(fieldnames(angrmr));
	posFields=sort(fieldnames(posture));
	%detection des champs à ajouter (tous ceux qui n'y sont pas encore)
	ifpos=1; addf=[];
	for ifld=1:length(angFields)
		if strcmp(angFields{ifld},posFields{ifpos}) ifpos=ifpos+1;
		else addf(end+1)=ifld;
		end
	end
	
	addFields=angFields(addf);
	for ifld=1:length(addFields)
    try,
		F=fieldnames(angrmr.(addFields{ifld}));
		
		for jfld=1:length(F)
			posture.(addFields{ifld}).(F{jfld})=angrmr.(addFields{ifld}).(F{jfld})(ifr);
		end
    end,
	end
	
end

%on remet les champs dans le meme ordre que la variable initiale
posture=orderfields(posture,fieldnames(angrmr));
