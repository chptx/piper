function r=rz(ang)
%RZ.m calculer la matrice de rotation le long l'axe Z
%
%	r=rz(ang)
%
%		Dépendance externe:
% 			Aucune
cs=cos(ang);ss=sin(ang);
r=[cs -ss 0; ss cs 0; 0 0 1];

	
