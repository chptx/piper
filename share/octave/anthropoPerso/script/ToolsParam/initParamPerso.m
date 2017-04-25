function [code,message]=initParamPerso(variable,value)
%
% function initParamPerso(variable,value);
%
% Initialises the values of parameters of the personalisation PIPER code
%
% Input: The global parameter "variable" is assigned the value "value"
%
% The list of parameters expected can be found by list=initParamPerso()
%
% Example:
%   initParamPerso('databaseDir', 'C:/local/Piper_Database');
%
% Christophe Lecomte, Aug.2016
% Work funded by the EU FP7 PIPER project
% University of SOuthampton
%
% See also: paramPerso, initParamPerso_Xtof, listParamPerso
%
global Lvariable Lvalue
%
code=0;          % return code
message='';      % return message
%
if nargin==0
    list={'databaseDir','root directory of PIPER statistical database';...
        'codeDir','root directory of PIPER perosnalisation codes';...
        'ANSURdir','root directory of PIPER ANSUR anthropometric dataset'};
    for j=1:size(list,1)
        disp([list{j,1},':',list{j,2}]);
    end
    % returns list as first output
    code=list;
elseif nargin==2
    k=0;
    for j=1:length(Lvariable)
        if strcmp(Lvariable{j},variable)
            k=j;
        end
    end
    %
    if ~k
        k=length(Lvariable)+1;
        eval(['Lvariable{k}=''',variable,''';']);
    end
    %
    Lvalue{k}=value;
    %
end
%