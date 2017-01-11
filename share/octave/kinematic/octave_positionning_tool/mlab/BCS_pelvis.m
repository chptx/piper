function [Orig,Q]=BCS_pelvis(RIAS,LIAS,RIPS,LIPS)
%Body Cordinate System of Pelvis
%Orig: Origin
%Q: Attitude matrice [x y z]
%

IPS=(RIPS+LIPS)/2;
Orig=(RIAS+LIAS)/2;
v=RIAS-LIAS; z=v/norm(v);
vx=Orig-IPS; vx=vx/norm(vx);
vy=cross(z,vx);y=vy/norm(vy);
x=cross(y,z);
Q=[x' y' z'];

end