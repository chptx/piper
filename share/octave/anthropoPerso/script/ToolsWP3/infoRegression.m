%function infoRegression(filenameRegression,filenameInfo)
%
% function infoRegression(filenameRegression,filenameInfo);
%
% Exports regression information 
%
% filenameRegression is the name of the mat file containing the regression
%                information
% filenameInfo is the name of a CSV file in which information will be
%                written
%
% % Please uncomment the lines below and comment the first line of this
% %       file if the script is called from the PIPER application
 arg_list = argv();
 filenameRegression=arg_list{1};
 filenameInfo=arg_list{2};
%
% C.Lecomte
% University of SOuthampton
% October 2016
% Work funded by the EU FP7 PIPER project 
%
%
load(filenameRegression)
%
XUheadings=regression.XUheadings;
%
nX=length(XUheadings);
%
A=cell(nX,1);
%

%
for j=1:nX
    A(j,1)=XUheadings(j);
end
%
myCSVwrite(filenameInfo,A,{});
%