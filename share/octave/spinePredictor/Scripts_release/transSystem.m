function systemt = transSystem(system,vect)
% Translate a cell array of local Coordinate Systems (CS) by the vector vect.
    N = size(system,1);
    systemt = system;
    
    for i=1:N
        systemt{i}(1,:) = system{i}(1,:) + vect;
    end

end