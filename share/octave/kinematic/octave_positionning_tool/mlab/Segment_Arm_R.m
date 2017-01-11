function Segment=Segment_Arm_R(ListofALs,ALs,Arm_R)
%
k=0;
NameAL='EL_R';id=find(strcmp(ListofALs,NameAL));
ELR=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=ELR;
NameAL='EM_R';id=find(strcmp(ListofALs,NameAL));
EMR=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=EMR;
NameAL='Center_Humerus_R';id=find(strcmp(ListofALs,NameAL));
Center_Humerus_R=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=Center_Humerus_R;

GHR=Center_Humerus_R;
Center_elbowR=(EMR+ELR)/2;
%
axuHumerusR=zeros(3);
%Definition of Y
axuHumerusR(:,2)=GHR-Center_elbowR;
axuHumerusR(:,2)=axuHumerusR(:,2)/norm(axuHumerusR(:,2));
%
%Definition of X
dER= ELR-EMR;
axuHumerusR(:,1)=cross(axuHumerusR(:,2),dER);
axuHumerusR(:,1)=axuHumerusR(:,1)/norm(axuHumerusR(:,1));
%
%Definition of Z
axuHumerusR(:,3)= cross(axuHumerusR(:,1),axuHumerusR(:,2));
axuHumerusR(:,3)= axuHumerusR(:,3)/norm(axuHumerusR(:,3));
%
Q=axuHumerusR;
Orig=GHR;

hold on;visu_axe(Q,Orig,200,'r');

%---local coordinates of bones meshes
ListOfBones=Arm_R.Bones;
for i=1:length(ListOfBones)
    v=Arm_R.Patch(i).vertices;
    f=Arm_R.Patch(i).faces;
    for j=1:size(v,1)
        v1=v(j,:)-Orig;
        v(j,:)=v1*Q;
    end
    Segment.Patch(i).vertices=v;
    Segment.Patch(i).faces=f;
end
    
%---local coordinates of joint centers
v1=Center_Humerus_R-Orig; Center_Humerus_R=v1*Q;
v1=Center_elbowR-Orig; Center_elbowR=v1*Q;


Segment.JointCenterProximal=[Orig, 1];
Segment.JointCenterDistal=[Center_elbowR, 1];
Segment.RamsisPointProximal='GSR';
Segment.RamsisPointDistal='GELR';
Segment.Toisb=[Q Orig'; 0,0,0,1];

end