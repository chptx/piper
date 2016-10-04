function Xrot = invRot3d(X,Theta)
% Inverse rotation of X with angle Theta=[thetax,thetay,thetaz].
    thetax = Theta(1);
    thetay = Theta(2);
    thetaz = Theta(3);
    Rx = [1 0 0; 0 cos(thetax) -sin(thetax); 0 sin(thetax) cos(thetax)];
    Ry = [cos(thetay) 0 sin(thetay); 0 1 0; -sin(thetay) 0 cos(thetay)];
    Rz = [cos(thetaz) -sin(thetaz) 0; sin(thetaz) cos(thetaz) 0; 0 0 1];
    % Rotation order : Rz->Rx->Ry
    
    Xrot = X';
    X1 = Ry\Xrot;
    X2 = Rx\X1;
    Xrot = (Rz\X2)';
end