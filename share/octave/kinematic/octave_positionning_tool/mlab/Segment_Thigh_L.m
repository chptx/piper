function Segment=Segment_Thigh_L(ListofALs,ALs,Thigh_L)
%
k=0;
NameAL='FEL_L'; id=find(strcmp(ListofALs,NameAL));
FELL=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1; TabLM(k).Name=NameAL; TabLM(k).Data=FELL;
NameAL='FEL_R';id=find(strcmp(ListofALs,NameAL));
FELR=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=FELR;
NameAL='FEM_L';id=find(strcmp(ListofALs,NameAL));
FEML=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=FEML;
NameAL='FEM_R';id=find(strcmp(ListofALs,NameAL));
FEMR=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=FEMR;

NameAL='Center_Hip_R';id=find(strcmp(ListofALs,NameAL));
Center_Hip_R=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=Center_Hip_R;
NameAL='Center_Hip_L';id=find(strcmp(ListofALs,NameAL));
Center_Hip_L=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=Center_Hip_L;
%
axuFemurL=zeros(3);
%
Center_Knee_L=(FEML+FELL)/2;
%Definition of Y
axuFemurL(:,2)=Center_Hip_L-(FEML+FELL)/2;
axuFemurL(:,2)=axuFemurL(:,2)/norm(axuFemurL(:,2));
%Definition of X
axuFemurL(:,1)= cross(axuFemurL(:,2),FEML-FELL);
axuFemurL(:,1)= axuFemurL(:,1)/norm(axuFemurL(:,1));
%Definition of Z
axuFemurL(:,3)=cross(axuFemurL(:,1),axuFemurL(:,2));
axuFemurL(:,3)=axuFemurL(:,3)/norm(axuFemurL(:,3));

Orig=Center_Hip_L;
Q=axuFemurL;

hold on; visu_axe(Q,Orig,200,'r');

%---local coordinates of bones meshes
ListOfBones=Thigh_L.Bones;
for i=1:length(ListOfBones)
    v=Thigh_L.Patch(i).vertices;
    f=Thigh_L.Patch(i).faces;
    for j=1:size(v,1)
        v1=v(j,:)-Orig;
        v(j,:)=v1*Q;
    end
    Segment.Patch(i).vertices=v;
    Segment.Patch(i).faces=f;
end

%---local coordinates of joint centers
v1=Center_Hip_L-Orig; Center_Hip_L=v1*Q;
v1=Center_Knee_L-Orig; Center_Knee_L=v1*Q;

Segment.JointCenterProximal=[Center_Hip_L, 1];
Segment.JointCenterDistal=[Center_Knee_L, 1];
Segment.RamsisPointProximal='GHUL';
Segment.RamsisPointDistal='GKNL';
Segment.Toisb=[Q Orig'; 0,0,0,1];

end