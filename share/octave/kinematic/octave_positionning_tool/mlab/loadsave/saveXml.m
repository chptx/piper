function saveXml(S,file,name, fmtNums,BOption)
%function saveXml(S,filename,[name], [fmtNums],[BOption])
%
% Saves structure or variable(s) S in xml format to a file.
%
% INPUT 
%   filename     filename 
%   S            Matlab variable or structure to store in file.
%   name				 name of the root element (optionnal, default defined in
%                xml_format)
%   fmtNums     optional, defines the numeric storage format, overrides
%   xml-format.m default value

%   Gilles Monnier, INRETS, 29/07/2004, Frédéric RENARD, Altran pour
%   Renault, 16/11/2004
%   Implementation:
%       Matlab v6.5 r13
%   Toolboxes:
%       general
%		Dépendance externe:
% 			xml_format
%   Historique des revisions majeures:
%       Rev 1.0 29/07/2004 : creation
%       Rev_1.1_16/11/2004 : ajout option fmtNums
%       Rev_1.2_07/06/2005 : ajout option BOption

if nargin<3, name=''; end
if nargin<4, fmtNums=''; end
if nargin<5, BOption=0; end

%=====================================================
str=xml_format(S,name,[],fmtNums);
str = ['<?xml version="1.0"?>' , sprintf('\n') ,...
		'<!-- written on ' datestr(now) ' by matlab -->' , sprintf('\n') ,...
		str];


if BOption,
	a=CodeStr(str);
	% ecriture du fichier
	fid = fopen(file, 'w'); fwrite(fid,a,'integer*2'); fclose(fid);
else,
	fid = fopen(file, 'w');
%   % write file header
%   fprintf(fid, '<?xml version="1.0"?>\n');
%   fprintf(fid, sprintf('<!-- written on %s by matlab -->\n\n', datestr(now)));
%   write XML string
  fprintf(fid,'%s',str);
%   close file
  fclose(fid);
end,

return,

