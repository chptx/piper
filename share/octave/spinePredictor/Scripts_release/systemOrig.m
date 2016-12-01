function X = systemOrig(system)
% Returns the location of the origins of the local Coordinate Systems (CS).
    
    X = zeros(size(system,1),size(system{1},2));
    for i=1:size(system,1)
        X(i,:) = system{i}(1,:);
    end
    
end