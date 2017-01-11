function Segment=Segment_Thigh_R(ListofALs,ALs,Thigh_R)

%
k=0;
NameAL='FEL_R';id=find(strcmp(ListofALs,NameAL));
FELR=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=FELR;
NameAL='FEM_R';id=find(strcmp(ListofALs,NameAL));
FEMR=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=FEMR;
NameAL='Center_Hip_R';id=find(strcmp(ListofALs,NameAL));
Center_Hip_R=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=Center_Hip_R;
%
%disp centre_hipR
axuFemurR=zeros(3);

Center_Knee_R=(FEMR+FELR)/2;
%
%Definition of Y
axuFemurR(:,2)=Center_Hip_R-Center_Knee_R;
axuFemurR(:,2)=axuFemurR(:,2)/norm(axuFemurR(:,2));
%Definition of X
axuFemurR(:,1)= cross(axuFemurR(:,2),FELR-FEMR);
axuFemurR(:,1)= axuFemurR(:,1)/norm(axuFemurR(:,1));
%Definition of Z
axuFemurR(:,3)=cross(axuFemurR(:,1),axuFemurR(:,2));
axuFemurR(:,3)=axuFemurR(:,3)/norm(axuFemurR(:,3));

Orig=Center_Hip_R;
Q=axuFemurR;

hold on; visu_axe(Q,Orig,200,'r');

%---local coordinates of bones meshes
ListOfBones=Thigh_R.Bones;
for i=1:length(ListOfBones)
    v=Thigh_R.Patch(i).vertices;
    f=Thigh_R.Patch(i).faces;
    for j=1:size(v,1)
        v1=v(j,:)-Orig;
        v(j,:)=v1*Q;
    end
    Segment.Patch(i).vertices=v;
    Segment.Patch(i).faces=f;
end

%---local coordinates of joint centers
v1=Center_Hip_R-Orig; Center_Hip_R=v1*Q;
v1=Center_Knee_R-Orig; Center_Knee_R=v1*Q;

Segment.JointCenterProximal=[Orig, 1];
Segment.JointCenterDistal=[Center_Knee_R, 1];
Segment.RamsisPointProximal='GHUR';
Segment.RamsisPointDistal='GKNR';
Segment.Toisb=[Q Orig'; 0,0,0,1];

end