function systemr = rotSystem(system,R)
% Rotate each local Coordinate System (CS) contained in the cell array
% 'system' with the rotation matrix R.
    N = size(system,1);
    systemr = cell(N,1);
    
    for i=1:N
        systemr{i} = zeros(4,3);
        for j=1:4
            systemr{i}(j,:) = (R*system{i}(j,:)')';
            if j ~= 1
                systemr{i}(j,:) = systemr{i}(j,:)/norm(systemr{i}(j,:));
        end
    end

end