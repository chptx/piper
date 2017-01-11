function Segment=Segment_Forearm_R(ListofALs,ALs,Forearm_R)
%
k=0;
NameAL='RS_R';id=find(strcmp(ListofALs,NameAL));
RSR=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=RSR;
NameAL='US_R';id=find(strcmp(ListofALs,NameAL));
USR=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=USR;
NameAL='EL_R';id=find(strcmp(ListofALs,NameAL));
ELR=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=ELR;
NameAL='Center_elbowR';id=find(strcmp(ListofALs,NameAL));
Center_elbowR=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=Center_elbowR;

axuRadiusR=zeros(3);
% Definition of Y
axuRadiusR(:,2)=ELR-RSR;
axuRadiusR(:,2)=axuRadiusR(:,2)/norm(axuRadiusR(:,2));
% Definition of X
axuRadiusR(:,1)=cross(USR-RSR,axuRadiusR(:,2));
axuRadiusR(:,1)=axuRadiusR(:,1)/norm(axuRadiusR(:,1));
% Definition of Z
axuRadiusR(:,3)=cross(axuRadiusR(:,1),axuRadiusR(:,2));
axuRadiusR(:,3)=axuRadiusR(:,3)/norm(axuRadiusR(:,3));
%
%
Q=axuRadiusR;
Orig=Center_elbowR;

hold on;visu_axe(Q,Orig,200,'r');

%---local coordinates of bones meshes
ListOfBones=Forearm_R.Bones;
for i=1:length(ListOfBones)
    v=Forearm_R.Patch(i).vertices;
    f=Forearm_R.Patch(i).faces;
    for j=1:size(v,1)
        v1=v(j,:)-Orig;
        v(j,:)=v1*Q;
    end
    Segment.Patch(i).vertices=v;
    Segment.Patch(i).faces=f;
end

%---local coordinates of joint centers
v1=RSR-Orig; RSR=v1*Q;
v1=USR-Orig; USR=v1*Q;
        
Segment.JointCenterProximal=[Orig, 1];
Segment.JointCenterDistal=[(RSR+USR)/2, 1];
Segment.RamsisPointProximal='GELR';
Segment.RamsisPointDistal='GHAR';
Segment.Toisb=[Q Orig'; 0,0,0,1];


end