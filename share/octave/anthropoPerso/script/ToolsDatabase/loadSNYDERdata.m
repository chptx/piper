function [Adata,Aheading]=loadSNYDERdata(SNYDERdir,loadMat,withBMI)
% loadSNYDERdata - Load the SNYDER data.
%
% [Adata,Aheading]=loadSNYDERdata(SNYDERdir);
% [Adata,Aheading]=loadSNYDERdata(SNYDERdir,loadMat);
%
% Input: - SNYDERdir, location of the SNYDER directory.
%        - loadMat, optional argument.  If loadMat, the data is loaded from 
%           a binary (Matlab) file that has the same name as the ASCII 
%           CSV file, except for the extension '.mat' instead of '.csv'.
% Output: - SNYDERdata, actual array of data, one row per subject, one column
%           per data type.
%         - SNYDERheading, label (data type description) of each column.
%
% The data has been xxx
%    (see http://xxx)
% 
% Information about the measurements and the codes used in the dataset 
%    can be found within xxx
% 
% Christophe Lecomte, 2016
% University of Southampton
% Work funded by the FP7 PIPER project
%
% Ref: xxx
%

if nargin<1
%   Seeks the address of the SNYDER directory among the PIPER parameters
   SNYDERdir=paramPerso('SNYDERdir');
end
%
strrep(SNYDERdir,'\',filesep);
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
    filenameCSV='snyder_withBMI.csv';
else
    filenameCSV='snyder.csv';
end
%
if loadMat
    %
    filenameMAT=regexprep(filenameCSV,'.csv$','.mat');
    load([SNYDERdir,filesep,filenameMAT]);
%
else
    nHeadRows=1;     % number of heading rows
    separator=',';   % separator between items
    alphaBnd='"';    % delimitor of string values
    isnumData=1;     % data is numeric
    [Adata,Aheading]=myCSVread([SNYDERdir,filesep,filenameCSV],...
                    nHeadRows,separator,alphaBnd,isnumData);
end
%