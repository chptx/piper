function systemr = rotSystemAngle(system,theta)
% Rotate each local Coordinate System (CS) contained in the cell array 
% 'system' with the angle theta = [thetax,thetay,thetaz] (rotation around 
% the x,y and z absolute Coordinate System axis).
    N = size(system,1);
    systemr = cell(N,1);
    
    for i=1:N
        systemr{i} = zeros(4,3);
        for j=1:4
            systemr{i}(j,:) = rot3d(system{i}(j,:),theta);
        end
    end

end