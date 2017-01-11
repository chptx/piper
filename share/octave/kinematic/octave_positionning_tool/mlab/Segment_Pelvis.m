function Segment=Segment_Pelvis(ListofALs,ALs,Pelvis)
%Body Cordinate System of Pelvis
%Orig: Origin
%Q: Attitude matrice [x y z]
%
k=0;
NameAL='ASIS_R';id=find(strcmp(ListofALs,NameAL));
RIAS=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=RIAS;
NameAL='ASIS_L';id=find(strcmp(ListofALs,NameAL));
LIAS=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=LIAS;
NameAL='PSIS_R';id=find(strcmp(ListofALs,NameAL));
RIPS=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=RIPS;
NameAL='PSIS_L';id=find(strcmp(ListofALs,NameAL));
LIPS=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=LIPS;
NameAL='Center_Hip_R';id=find(strcmp(ListofALs,NameAL));
Center_Hip_R=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=Center_Hip_R;
NameAL='Center_Hip_L';id=find(strcmp(ListofALs,NameAL));
Center_Hip_L=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=Center_Hip_L;


NameAL='VC1';id=find(strcmp(ListofALs,NameAL));
VC1=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VC1;
NameAL='VL5';id=find(strcmp(ListofALs,NameAL));
VL5=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VL5;
NameAL='DL5';id=find(strcmp(ListofALs,NameAL));
DL5=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DL5;



IPS=(RIPS+LIPS)/2;
%Orig=(RIAS+LIAS)/2;
Orig=(Center_Hip_L+Center_Hip_R)/2; % proximal joint center
v=RIAS-LIAS; z=v/norm(v);
vx=Orig-IPS; vx=vx/norm(vx);
vy=cross(z,vx);y=vy/norm(vy);
x=cross(y,z);
Q=[x' y' z'];

hold on; visu_axe(Q,Orig,200,'r');

Toisb=[x' y' z' Orig';
       0  0  0    1];

%---local coordinates of bones meshes
ListOfBones=Pelvis.Bones;
for i=1:length(ListOfBones)
    v=Pelvis.Patch(i).vertices;
    f=Pelvis.Patch(i).faces;
    for j=1:size(v,1)
        v1=v(j,:)-Orig;
        v(j,:)=v1*Q;
    end
    Segment.Patch(i).vertices=v;
    Segment.Patch(i).faces=f;
end

%Center_Vertebra_L5=[-5.724255, 142.055,	-806.925];
[QL5,OrigL5]=BCS_Spine('Body_Lumbar_L5',VL5,DL5,VC1,VL5,'endplate_up_L5.stl','endplate_down_L5.stl');
%-- local coordinates of other points
v1=Center_Hip_L-Orig; Center_Hip_L=v1*Q;
v1=Center_Hip_R-Orig; Center_Hip_R=v1*Q;
%v1=Center_Vertebra_L5-Orig; Center_Vertebra_L5=v1*Q;
v1=OrigL5-Orig; OrigL5=v1*Q;


Segment.JointCenterProximal=[Orig, 1];
Segment.JointCenterDistal=[Center_Hip_R, 1];
Segment.JointCenterDistal2=[Center_Hip_L, 1];
%Segment.JointCenterDistal3=[Center_Vertebra_L5, 1];
Segment.JointCenterDistal3=[OrigL5, 1];
Segment.RamsisPointProximal='GHZ';
Segment.RamsisPointDistal='GHUR';
Segment.RamsisPointDistal2='GHUL';
%Segment.RamsisPointDistal3='GLK';
Segment.RamsisPointDistal3='L5';
Segment.Toisb=[x' y' z' Orig';
               0  0  0    1];

end