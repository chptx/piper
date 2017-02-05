function [Adata,Aheading]=loadSNYDERreference(SNYDERdir,withBMI)
% loadSNYDERreference - Load the SNYDER reference file.
%
% [Adata,Aheading]=loadSNYDERreference(SNYDERdir);
%
% Input: - SNYDERdir, location of the SNYDER directory.
% Output: - Adata, actual array of data, one row per subject, one column
%           per data type.
%         - Aheading, label (data type description) of each column.
%
% Christophe Lecomte, 2017
% University of Southampton
% Work funded by the FP7 PIPER project
%

if nargin<1
%   Seeks the address of the SNYDER directory among the PIPER parameters
   SNYDERdir=paramPerso('SNYDERdir');
end
%
strrep(SNYDERdir,'\',filesep);
%
if nargin<2
    withBMI=1;
end
%
% Note that the name (and location) of the  
filenameCSV='Reference_snyder_withBMI_withGroup.csv';
%
nHeadRows=1;     % number of heading rows
separator=',';   % separator between items
alphaBnd='"';    % delimitor of string values
isnumData=0;     % data is numeric
[Adata,Aheading]=myCSVread([SNYDERdir,filesep,filenameCSV],...
    nHeadRows,separator,alphaBnd,isnumData);
%