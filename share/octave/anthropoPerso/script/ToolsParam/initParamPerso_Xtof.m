function []=initParamPerso_Xtof()
%
% function initParamPerso_Xtof();
%
% Example of initialisation of personalisation tools of the PIPER project
%
% Christophe Lecomte, Aug.2016
% Work funded by the EU FP7 PIPER project
% University of SOuthampton
%
% See also: start, paramPerso, initParamPerso_Xtof
%
[~,hostname]= system('hostname');
%
% TODO remove all this local path
if strfind(hostname,'UOS')
    piperRoot='C:\local\LecomtePiper';
elseif strfind(hostname,'Darios')
    piperRoot='C:\Data\Clocal\LecomtePiper';
elseif strfind(hostname,'DESKTOP-MOJG0P2')
    piperRoot='E:\Data\Clocal\LecomtePiper';
elseif strfind(hostname,'DESKTOP-43EQ0O2')
    piperRoot='C:\Data\Clocal\LecomtePiper';
else
    error('Unsupported host for this script')
end
%
initParamPerso('databaseDir',...
    [piperRoot,filesep,'Piper_Deliverables',filesep,'Piper_Database']);
initParamPerso('codeDir',...
    [piperRoot,filesep,'Piper_Codes']);
initParamPerso('resultsDir',...
    [piperRoot,filesep,'Piper_Results']);
%
initParamPerso('ANSURdir',...
    [paramPerso('databaseDir'),filesep,'Dataset_Ansur_1989']);
initParamPerso('SNYDERdir',...
    [paramPerso('databaseDir'),filesep,'Dataset_Snyder_1977']);
initParamPerso('CCTANTHROdir',...
    [paramPerso('databaseDir'),filesep,'Dataset_CCTanthro_2017']);
%
%