function [fileName,refInfo]=infoAnthropo_SNYDER(DatabaseDir,CodeDir)
%
% function fileName=infoAnthropo_SNYDER(DatabaseDir);
%          [fileName,refInfo]=infoAnthropo_SNYDER(DatabaseDir,CodeDir);
%
% Returns the adddress of a file that contains information about the
%    SNYDER dataset.
%
% Input: - DatabaseDir, adddress of the statistical database
%        - CodeDir, address of the statistical tools that include the
%                       anthropometric tools
% Output: - fileName, address of the reference file that contains the
%              information about the fields of the SNYDER dataset.
%              Data is stored in CSV (ascii) format.  The first rows
%              contains the headings that include
%                "Reference Code, SNYDER88": codes of measurements
%                "Unit" as mm, hg, etc.
%                "Posture" as standingSNYDER88 or sittingSNYDER88
%                "Description": a description of the measurements
%                "Support WP3": a flag that indicates if the measurement
%                             is supported as a WP3 target
%         - refInfo, information from the 'fileName' reference file saved 
%                in a structure format.
%
% %
% % Please uncomment the lines below and comment the first line of this 
% %       file if the script is called from the PIPER application
% arg_list = argv();
% DatabaseDir=arg_list{1};
% CodeDir=arg_list{2};
%
fileName=[DatabaseDir,filesep,'Dataset_Snyder_1977',filesep,...
    'Reference_snyder_withBMI.csv'];
%
if nargout>=2
    % This is to access myCSVread.m
    if nargin>=2
        addpath([CodeDir,filesep,'ToolsDatabase'])
    end
    %
    nHeadRows=1;
    [Adata,Aheading]=myCSVread(fileName,nHeadRows);
    %
    Afields=strrep(Aheading,' ','');
    Afields=strrep(Afields,',','_');
    %
    refInfo=struct;
    %
    for j=1:length(Afields)
        refInfo.(Afields{j})=Adata(:,j);
    end
    %
end
%
%