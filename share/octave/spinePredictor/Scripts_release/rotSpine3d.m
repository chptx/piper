function [systemRot,R,thetaz] = rotSpine3d(locSystem)
% Returns the cell of local Coordinate System (CS) so that the spine is 
% along the x-axis (absolute Coordinate System) facing up (rotation with R 
% matrix) and so that the L5 and C7 are both on the x-axis (thetaz 
% rotation).
    
    orig = locSystem{1}(1,:); % L5 location.
    for i=1:size(locSystem,1)
        locSystem{i}(1,:) = locSystem{i}(1,:) - orig; % Translation so that L5 is at the origin.
    end
	R = [0 1 0; 1 0 0; 0 0 -1]'*locSystem{1}(2:end,:); % Rotation that makes the first local CS as Yloc=X, Zloc=-Z and Xloc=Y.
    
    locSystem1 = cell(size(locSystem));
    for i=1:size(locSystem,1)
        locSystem1{i} = zeros(size(locSystem{i}));
        for j=1:size(locSystem{i},1)
            locSystem1{i}(j,:) = (R*locSystem{i}(j,:)')'; % First rotation.
        end
    end
    
    V = locSystem1{end}(1,:);
    thetaz = atan2(-V(2),V(1)); % Rotation angle along z in order to place the final point of the spine on the x-z plane
    
    systemRot = cell(size(locSystem));
    for i=1:size(locSystem,1)
        for j=1:size(locSystem{1},1)
            systemRot{i}(j,:) = rot3d(locSystem1{i}(j,:),[0,0,thetaz]); % Second rotation.
        end
    end
    
end



