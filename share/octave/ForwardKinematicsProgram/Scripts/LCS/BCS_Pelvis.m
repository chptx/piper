function Q= BCS_Pelvis(Center_Hip_R, Center_Hip_L,Center_Vertebra_L5)
%BCS_Pelvis defines the LCS of the pelvis
%
Orig=(Center_Hip_L+Center_Hip_R)/2; % proximal joint center
vz=Center_Hip_R-Center_Hip_L; z=vz/norm(vz);
vy=Center_Vertebra_L5-Orig;
x=cross(vy,z); x=x/norm(x);
y=cross(z,x);
Q=[x' y' z'];        
end