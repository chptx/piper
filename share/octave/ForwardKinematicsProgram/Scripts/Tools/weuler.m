function res=weuler(r,angref)

%WEULER.m detremine les trois angles Euler a partir de la matrice de rotation.
%       deduit les angles d'orientation psi, teta et phi du referentiel
%       chainon iref a partir de la matrice des cosinus directeurs       
%       on suppose que les rotations s'effectuent dans l'ordre 
%       psi (autour de z), teta (y) puis phi (x) quand on passe du
%       referentiel general au referentiel chainon
%
%	angref(3): les trois angles referentiels psi,teta,phi
%
%	[psi,teta,phi]=weuler(r,angref)
%

if nargin==1
    angref=[0 0 0];
end


epsi=1.e-6; 

%---valeurs possibles pour teta
st2=-r(3,1);
if abs(st2)<epsi 
	st2=0;
	teta2(1)=0;
	teta2(2)=pi;
elseif abs(abs(st2)-1)<epsi
	teta2(1)=pi/2;
	teta2(2)=-pi/2;
else
	teta2(1)=asin(st2);
	q=abs(st2);
	aa=st2/q;
	teta2(2)=pi*aa-teta2(1);
end

%---on calcule les solutions qui en decoulent
for i=1:2
	ct2=cos(teta2(i));
	if abs(ct2)<epsi
		phi2(i)=0;
		st1=-r(1,2);
           	ct1=r(2,2);
                if abs(st1)<epsi
			psi2(i)=(1-ct1)*pi/2;
		elseif abs(ct1)<epsi 
			psi2(i)=st1*pi/2;
           	else
                	psi2(i)=atan2(st1,ct1);
           	end
      	else
	% ------------       pour psi
         	st1= r(2,1)/ct2;
         	ct1=r(1,1)/ct2;
                if abs(st1)<=epsi 
			psi2(i)=(1-ct1)*pi/2;
                elseif abs(ct1)<=epsi 
			psi2(i)=st1*pi/2;
         	else
                	psi2(i)=atan2(st1,ct1);
         	end
	%------------        et pour phi
           	st3=r(3,2)/ct2;
           	ct3=r(3,3)/ct2;
                if abs(st3)<epsi
			phi2(i)=(1-ct3)*pi/2;
		elseif abs(ct3)<epsi 
			phi2(i)=st3*pi/2;
           	else
                	phi2(i)=atan2(st3,ct3);
           	end
      end
end

%----------------------on retient la solution du moindre
%                         deplacement angulaire global
for i=1:2
   	%som(i)=abs(phi2(i))+abs(teta2(i))+abs(psi2(i));
	som(i)=abs(phi2(i)-angref(3))+abs(teta2(i)-angref(2))+...
		abs(psi2(i)-angref(1));
end
isol=1;
if som(2)<som(1)
	isol=2;
end
phi=phi2(isol);
teta=teta2(isol);
psi=psi2(isol);
res=[psi, teta, phi];
