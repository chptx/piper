function Xrot = rot3d(X,Theta)
% Rotate the list of point X by the angles in Theta =
% [thetax,thetay,thetaz]. Rotation order = Rz->Rx->Ry.
% (rotation around the x,y and z absolute Coordinate System (CS) axis).
    thetax = Theta(1);
    thetay = Theta(2);
    thetaz = Theta(3);
    Rx = [1 0 0; 0 cos(thetax) -sin(thetax); 0 sin(thetax) cos(thetax)];
    Ry = [cos(thetay) 0 sin(thetay); 0 1 0; -sin(thetay) 0 cos(thetay)];
    Rz = [cos(thetaz) -sin(thetaz) 0; sin(thetaz) cos(thetaz) 0; 0 0 1];
    
    Xrot = X';
    X1 = Rz*Xrot;
    X2 = Rx*X1;
    Xrot = (Ry*X2)';
end