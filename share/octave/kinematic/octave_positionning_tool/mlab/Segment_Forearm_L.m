function Segment=Segment_Forearm_L(ListofALs,ALs,Forearm_L)
%
k=0;
NameAL='RS_L';id=find(strcmp(ListofALs,NameAL));
RSL=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=RSL;
NameAL='US_L';id=find(strcmp(ListofALs,NameAL));
USL=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=USL;
NameAL='EL_L';id=find(strcmp(ListofALs,NameAL));
ELL=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=ELL;
NameAL='Center_elbowL';id=find(strcmp(ListofALs,NameAL));
Center_elbowL=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=Center_elbowL;


%
axuRadiusL=zeros(3);
% Definition of Y
axuRadiusL(:,2)=ELL-RSL;
axuRadiusL(:,2)=axuRadiusL(:,2)/norm(axuRadiusL(:,2));
% Definition of X
axuRadiusL(:,1)=cross(RSL-USL,axuRadiusL(:,2));
axuRadiusL(:,1)=axuRadiusL(:,1)/norm(axuRadiusL(:,1));
% Definition of Z
axuRadiusL(:,3)=cross(axuRadiusL(:,1),axuRadiusL(:,2));
axuRadiusL(:,3)=axuRadiusL(:,3)/norm(axuRadiusL(:,3));
%
Q=axuRadiusL;
Orig=Center_elbowL;

hold on;visu_axe(Q,Orig,200,'r');

%---local coordinates of bones meshes
ListOfBones=Forearm_L.Bones;
for i=1:length(ListOfBones)
    v=Forearm_L.Patch(i).vertices;
    f=Forearm_L.Patch(i).faces;
    for j=1:size(v,1)
        v1=v(j,:)-Orig;
        v(j,:)=v1*Q;
    end
    Segment.Patch(i).vertices=v;
    Segment.Patch(i).faces=f;
end

v1=RSL-Orig; RSL=v1*Q;
v1=USL-Orig; USL=v1*Q;

Segment.JointCenterProximal=[Orig, 1];
Segment.JointCenterDistal=[(RSL+USL)/2, 1];
Segment.RamsisPointProximal='GELL';
Segment.RamsisPointDistal='GHAL';
Segment.Toisb=[Q Orig'; 0,0,0,1];

end