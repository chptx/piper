function [errorCode,errorMessage]=start()
%
% function [errorCode,errorMessage]=start();
%
% Start the personalisation PIPER code by initialising the (global)
%     parameters and updating the octave/matlab path.
%
% Please update this script or create a similar one to assign your own 
%     parameters.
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

% There are two steps:
% step 1: assign the values of the parameters (see paramPerso for a full 
%                                                                  list)
% step2: add the path, using the "addpathPerso" script
%
chdir('ToolsParam');
% Step 1 (update this part to assign your own parameter values):
initParamPerso_Xtof();
% Step 2
[errorCode,errorMessage]=addpathPerso();
if errorCode
    error(errorMessage);
end
%
cd ..
%