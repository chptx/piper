d2r=pi/180;
q1=45*d2r;
q2=10*d2r;
q3=30*d2r;
%R=rz(q1)*rx(q2)*ry(q3);
%angles=rotro2eu('ZXY',R)/d2r
% Rzyx=rz(q1)*ry(q2)*rx(q3);
% %[psi,teta,phi]=weuler_zyx(Rzyx,[0 0 0]);
% angles=rotro2eu('XYZ',Rzyx)/d2r
% 
% RXYZ=rx(q3)*ry(q2)*rz(q1);
Rzxy=rz(q1)*rx(q2)*ry(q3);
angles=rotro2eu('YXZ',Rzxy)/d2r;

