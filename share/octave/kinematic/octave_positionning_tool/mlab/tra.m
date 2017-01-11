function visu_axe(rep,orig,eche,couleur)
%TRA_XYZ.m tracer X Y Z axes centrer a orig avec la matrice
%	d'attitude rep=[x y z]
%	eche: echelle
%
%
x=[eche 0 0];y=[0 eche 0];z=[0 0 eche];


v=[orig;x];
plot3(v(:,1),v(:,2),v(:,3),couleur);
text(v(2,1),v(2,2),v(2,3),'X');
v=[orig;y];
hold on; plot3(v(:,1),v(:,2),v(:,3),couleur);
text(v(2,1),v(2,2),v(2,3),'Y');
v=[orig;z];
hold on; plot3(v(:,1),v(:,2),v(:,3),couleur);
text(v(2,1),v(2,2),v(2,3),'Z');
end