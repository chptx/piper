function systemfin = vert2system(system,systemS,Rstand)
% Creates a cell of the vertebrae's local Coordinate Systems (CS) based on 
% the original posture local CS, the transformed spline local CS and 
% the rotation matrices from the rotation of the original posture spline's 
% local CS and the original posture's vertebrae's local CS.

% Copyright (C) 2017 UCBL-IFSTTAR
% 
% This file is part of the PIPER Framework
%
% The PIPER Framework is free software; you can redistribute it and/or
% modify it under the terms of the GNU General Public License
% as published by the Free Software Foundation; either version 2
% of the License, or (at your option) any later version.
% 
% The PIPER Framework is distributed in the hope that it will be useful,
% but WITHOUT ANY WARRANTY; without even the implied warranty of
% MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
% GNU General Public License for more details.
% 
% You should have received a copy of the GNU General Public License
% along with this program; if not, see <http://www.gnu.org/licenses/>.
% 
% Contributors: 
% Marc Gardegaront, LBMC, Université Claude Bernard Lyon 1 / IFSTTAR
% Bertrand Fréchède, LBMC, Université Claude Bernard Lyon 1 / IFSTTAR
% 
% This work has received funding from the European Union Seventh Framework 
% Program ([FP7/2007-2013]) under grant agreement 605544 [PIPER project]).
%
% Contact:
% www.piper-project.org
%%
    systemfin = system;
    for i=1:size(systemS)
        systemfin(i,:) = rotSystem(systemS(i),Rstand{i});
        systemfin{i}(1,:) = systemS{i}(1,:); % The vertebrae location remains the same.
    end
end