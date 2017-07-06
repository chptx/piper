% Copyright (C) 2017 Christophe Lecomte (University of Southampton)
% This file is part of the PIPER Framework.
% Version: 1.0.0
% 
% The PIPER Framework is free software: you can redistribute it and/or
% modify it under the terms of the GNU General Public License as published
% by the Free Software Foundation, either version 2 of the License, or (at
% your option) any later version.
% 
% The PIPER Framework is distributed in the hope that it will be useful,
% but WITHOUT ANY WARRANTY; without even the implied warranty of
% MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
% General Public License for more details. You should have received a copy
% of the GNU General Public License along with the PIPER Framework.
% If not, see <http://www.gnu.org/licenses/>.
% 
% Contributors include Christophe Lecomte (University of Southampton)
% 
% This work has received funding from the European Union Seventh Framework
% Program ([FP7/2007-2013]) under grant agreement 605544 [PIPER project]).
% 
function [Adata,Aheading]=loadCCTANTHROreference(CCTANTHROdir,withBMI)
% loadCCTANTHROreference - Load the CCTANTHRO reference file.
%
% [Adata,Aheading]=loadCCTANTHROreference(CCTANTHROdir);
%
% Input: - CCTANTHROdir, location of the CCTANTHRO directory.
% Output: - Adata, actual array of data, one row per subject, one column
%           per data type.
%         - Aheading, label (data type description) of each column.
%
% Christophe Lecomte, 2017
% University of Southampton
% Work funded by the FP7 PIPER project
%

if nargin<1
%   Seeks the address of the CCTANTHRO directory among the PIPER parameters
   CCTANTHROdir=paramPerso('CCTANTHROdir');
end
%
strrep(CCTANTHROdir,'/',filesep);
strrep(CCTANTHROdir,'\',filesep);
%
if nargin<2
    withBMI=1;
end
%
% Note that the name (and location) of the  
filenameCSV='Reference_cctanthro_withBMI.csv';
%
nHeadRows=1;     % number of heading rows
separator=',';   % separator between items
alphaBnd='"';    % delimitor of string values
isnumData=0;     % data is numeric
[Adata,Aheading]=myCSVread([CCTANTHROdir,filesep,filenameCSV],...
    nHeadRows,separator,alphaBnd,isnumData);
%
