function [Adata,Aheading]=loadCCTANTHROdata(CCTANTHROdir,loadMat,withBMI)
% loadCCTANTHROdata - Load the CCTANTHRO data.
%
% [Adata,Aheading]=loadCCTANTHROdata(CCTANTHROdir);
% [Adata,Aheading]=loadCCTANTHROdata(CCTANTHROdir,loadMat);
%
% Input: - CCTANTHROdir, location of the CCTANTHRO directory.
%        - loadMat, optional argument.  If loadMat, the data is loaded from 
%           a binary (Matlab) file that has the same name as the ASCII 
%           CSV file, except for the extension '.mat' instead of '.csv'.
% Output: - CCTANTHROdata, actual array of data, one row per subject, one column
%           per data type.
%         - CCTANTHROheading, label (data type description) of each column.
%
% The data has been furnished by CEESAR in the context of the PIPER project
% 
% Information about the measurements and the codes used in the dataset 
%    can be found within the CCTANTHRO reports.
% 
% Christophe Lecomte, 2017
% University of Southampton
% Work funded by the FP7 PIPER project
%
%

if nargin<1
%   Seeks the address of the CCTANTHRO directory among the PIPER parameters
   CCTANTHROdir=paramPerso('CCTANTHROdir');
end
%
strrep(CCTANTHROdir,'/',filesep);
%
if nargin<2
    loadMat=0;
end
%
if nargin<3
    withBMI=1;
end
%
% Note that the name (and location) of the  
if withBMI
    filenameCSV='cctanthro_withBMI.csv';
else
    filenameCSV='cctanthro.csv';
end
%
loadMat = 0
if loadMat
    %
    filenameMAT=regexprep(filenameCSV,'.csv$','.mat');
    load([CCTANTHROdir,filesep,filenameMAT]);
%
else
    nHeadRows=1;     % number of heading rows
    separator=',';   % separator between items
    alphaBnd='"';    % delimitor of string values
    isnumData=1;     % data is numeric
    [Adata,Aheading]=myCSVread([CCTANTHROdir,filesep,filenameCSV],...
                    nHeadRows,separator,alphaBnd,isnumData);
end
