function r=ry(ang)
%RZ.m calculer la matrice de rotation le long l'axe Y
%
%	r=ry(ang)
%
%		Dépendance externe:
% 			Aucune
cs=cos(ang);ss=sin(ang);
r=[cs 0 ss; 0 1 0; -ss 0 cs];

	
