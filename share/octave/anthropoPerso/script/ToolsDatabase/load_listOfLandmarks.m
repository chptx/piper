function [lmkBinNumber, lmkRefCode, lmkVersion]   = ...
                     load_listOfLandmarks(fileLandmarkInfo)
% load_listOfLandmarks - Loads a list of landmarks from a dataset
%
% function [lmkBinNumber,lmkRefCode,lmkVersion]=load_listOfLandmarks(fileName);
%
% input: fileName, address of the file containing the information
% ======
% output: info about the j-th landmark is defined by
% =======   . lmkBinNumber(j) -> bin number in dataset
%           . lmkRefCode{j}   -> reference code in database
%           . lmkVersion{j}   -> version of the reference code
%
% C.Lecomte
% University of Southampton
% Aug.2015
% Code written in the context of work funded by the EU FP7 Piper project
%

% =================
% SHOULD CHANGE THE RULES SO THAT ALL INFO FILES ARE IN CSV 
%      FORMAT WITH *.CSV EXTENSION...
% [~,~,rawListLandmarks]=xlsread(fileLandmarkInfo);
fileLandmarkInfo=strrep(fileLandmarkInfo,'.xlsx','.csv');
fileLandmarkInfo=strrep(fileLandmarkInfo,'.xls','.csv');
[~,~,rawListLandmarks]=myCSVread(fileLandmarkInfo);
% =================
if ~strcmp(rawListLandmarks{1,1},'bin number in dataset')
    error(['check first column of landmark descriptions - in ',fileLandmarkInfo])
end
if ~strcmp(rawListLandmarks{1,2},'reference code')
    error(['check first column of landmark descriptions - in ',fileLandmarkInfo])
end
if ~strcmp(rawListLandmarks{1,3},'version')
    error(['check first column of landmark descriptions - in ',fileLandmarkInfo])
end
%
lmkBinNumber=zeros(size(rawListLandmarks,1)-1,1);
lmkRefCode=cell(size(rawListLandmarks,1)-1,1);
lmkVersion=cell(size(rawListLandmarks,1)-1,1);
for j=2:size(rawListLandmarks,1)
    lmkBinNumber(j-1)=str2num(rawListLandmarks{j,1});
    lmkRefCode{j-1}=rawListLandmarks{j,2};
    lmkVersion{j-1}=rawListLandmarks{j,3};
end
%