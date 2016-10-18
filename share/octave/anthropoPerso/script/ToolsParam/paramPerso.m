function [value,errorCode,errorMessage]=paramPerso(variable)
%
% function [value,errorCode,errorMessage]=paramPerso(variable);
%
% Returns values of parameters of the personalisation PIPER code
%
% Input: variable, a global variable that contains the parameter value
% Output: value, the desired parameter value.
%         errorCode, return error code.  If errorCode=0, the desired value exists
%               and has been returned.  Otherwise, a problem occured and
%               an error message is returned in "errorMessage".
%         errorMessage, error message returned if an error occured (if errorCode~=0).
%
% The current list of parameters can be found by a call to
%    [Lvariable,Lvalue]=paramPerso();
%
%    output: Lvariable, cell array of names of variables
%            Lvalue, cell array of corresponding values
%
% Christophe Lecomte, Aug.2016
% Work funded by the EU FP7 PIPER project
% University of Southampton
%
global Lvariable Lvalue
%
value='';             % output
errorCode=0;          % returned error code
errorMessage='';      % returned error message
%
if nargin==0
    value=Lvariable;
    errorCode=Lvalue;
else
    k=0;
    for j=1:length(Lvariable)
        if strcmp(Lvariable{j},variable)
            k=j;
        end
    end
    %
    if ~k
        errorCode=1;
        errorMessage=['The variable ',variable,' is not a supported parameter.'];
    elseif isempty(Lvalue{k})
        errorCode=2;
        errorMessage=['Please initialise ',variable,' using initParamPerso.'];
    else
        value=Lvalue{k};
    end
end
%
%