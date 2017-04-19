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