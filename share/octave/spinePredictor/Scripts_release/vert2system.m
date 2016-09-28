function systemfin = vert2system(system,systemS,Rstand)
% Creates a cell of the vertebrae's local Coordinate Systems (CS) based on 
% the original posture local CS, the transformed spline local CS and 
% the rotation matrices from the rotation of the original posture spline's 
% local CS and the original posture's vertebrae's local CS.
    systemfin = system;
    for i=1:size(systemS)
        systemfin(i,:) = rotSystem(systemS(i),Rstand{i});
        systemfin{i}(1,:) = systemS{i}(1,:); % The vertebrae location remains the same.
    end
end