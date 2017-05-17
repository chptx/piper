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
