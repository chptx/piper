function r=rx(ang)
%RZ.m calculer la matrice de rotation le long l'axe Y
%
%	r=rx(ang)
%
%		Dépendance externe:
% 			Aucune

cs=cos(ang);ss=sin(ang);
r=[1 0 0; 0 cs -ss; 0 ss cs];

	
