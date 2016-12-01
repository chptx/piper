function [errorCode,errorMessage]=addpathPerso()
%
% function [errorCode,errorMessage]=addpathPerso();
%
% Add octave/matlab path for the personalisation PIPER code
%
% Output: errorCode, return error code.  If errorCode~=0, a problem occured
%            and an error message is returned in "errorMessage".
%         errorMessage, error message returned if an error occured.
%
% Christophe Lecomte, Aug.2016
% Work funded by the EU FP7 PIPER project
% University of Southampton
%
%
[codeDir,errorCode,errorMessage]=paramPerso('codeDir');
%
if errorCode
    error(errorMessage)
end
%
addpath(codeDir);
addpath([codeDir,filesep,'PersoAnthropo']);
addpath([codeDir,filesep,'PersoArticulation']);
addpath([codeDir,filesep,'PersoSSM']);
addpath([codeDir,filesep,'ToolsParam']);
addpath([codeDir,filesep,'ToolsDatabase']);
addpath([codeDir,filesep,'ToolsWP3']);
addpath([codeDir,filesep,'ToolsOther']);
%
% addpath([codeDir,filesep,'yyyDevelopments',filesep,...
%     'ToolsRightLowerLimb',filesep,'scans']);
% addpath([codeDir,filesep,'yyyDevelopments',filesep,...
%     'ToolsRightLowerLimb',filesep,'scans',filesep,'CCTc649']);
% addpath([codeDir,filesep,'yyyDevelopments',filesep,...
%     'ToolsRightLowerLimb',filesep,'scans',filesep,'CCTc673']);
% addpath([codeDir,filesep,'yyyDevelopments',filesep,...
%     'ToolsRightLowerLimb',filesep,'ReferencePostures']);
% addpath([codeDir,filesep,'yyyDevelopments',filesep,...
%     'ToolsRightLowerLimb',filesep,'output']);
% addpath([codeDir,filesep,'yyyDevelopments',filesep,...
%     'ToolsRightLowerLimb',filesep,'loadsave']);
% addpath([codeDir,filesep,'yyyDevelopments',filesep,...
%     'ToolsRightLowerLimb',filesep,'kinematic']);
% addpath([codeDir,filesep,'yyyDevelopments',filesep,...
%     'ToolsRightLowerLimb']);
% addpath([codeDir,filesep,'yyyDevelopments']);
%
%
%