function [X] = loadXml( file )
%function [X] = loadXml( file )
%
% Loads XML file and converts it into Matlab structure or variable.
%
% INPUT 
%   file     filename of xml file written with xml_save
%
% OUTPUT 
%   X        structure variable containing file contents
%

%   Gilles Monnier, INRETS, 29/07/2004
%   Implementation:
%       Matlab v6.5 r13
%   Toolboxes:
%       general
%   Dépendance externe :
% 			xml_parse
%   Historique des revisions majeures:
%       Rev 1.0 29/07/2004 : creation


% check input parameters
if (nargin<1) error([mfilename,' requires 1 parameter: filename.']); end

% check existence of file
if (~exist(file)) error([mfilename, ': could not find ', file]); end

%-----------------------------------------------
fid = fopen(file, 'r');
if fid==-1 error(['Error while opening file ', file, ' for reading.']); end

% parse file content into blocks
str = char(fread(fid)'); % read in whole file
fclose(fid);

if ~isequal(str(1:5),'<?xml'),
  fid = fopen(file, 'r'); a=fread(fid,Inf,'integer*2')'; fclose(fid);
  str=unCodeStr(a);
end,

%-----------------------------------------------
% parse content, identify blocks
X = xml_parse(str);

return,

