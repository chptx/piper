function pointRot = rotvect(point, vect, angle, center)
% Returns a point rotated around the axis defined by 'vect' by the angle
% 'angle' in rad. 'center' is optional it is the center of rotation 
% (default is [0 0 0]).
    if ~exist('center','var')
        center = [0 0 0];
    end
    
    for i=1:size(point,1)
        point(i,:) = point(i,:) - center;
    end

    R = [vect(1)^2*(1-cos(angle))+cos(angle) vect(1)*vect(2)*(1-cos(angle))-vect(3)*sin(angle) vect(1)*vect(3)*(1-cos(angle))+vect(2)*sin(angle); ...
        vect(1)*vect(2)*(1-cos(angle))+vect(3)*sin(angle) vect(2)^2*(1-cos(angle))+cos(angle) vect(2)*vect(3)*(1-cos(angle))-vect(1)*sin(angle); ...
        vect(1)*vect(3)*(1-cos(angle))-vect(2)*sin(angle) vect(2)*vect(3)*(1-cos(angle))+vect(1)*sin(angle) vect(3)^2*(1-cos(angle))+cos(angle)];
    
    pointRot = (R*point')';
    for i=1:size(point,1)
        pointRot(i,:) = pointRot(i,:) + center;
    end

end