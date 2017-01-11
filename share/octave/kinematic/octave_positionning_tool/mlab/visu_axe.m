function visu_axe(Q,orig,eche,couleur)
%TRA_XYZ.m tracer X Y Z axes centrer a orig avec la matrice
%	d'attitude rep=[x y z]
%	eche: echelle
%
%

x=orig+Q(:,1)'*eche;
v=[orig;x];
plot3(v(:,1),v(:,2),v(:,3),couleur);
text(v(2,1),v(2,2),v(2,3),'X');
y=orig+Q(:,2)'*eche;
v=[orig;y];
hold on; plot3(v(:,1),v(:,2),v(:,3),couleur);
text(v(2,1),v(2,2),v(2,3),'Y');
z=orig+Q(:,3)'*eche;
v=[orig;z];
hold on; plot3(v(:,1),v(:,2),v(:,3),couleur);
text(v(2,1),v(2,2),v(2,3),'Z');
end