function Segment=Segment_Arm_L(ListofALs,ALs,Arm_L)
%
k=0;
NameAL='EL_L';id=find(strcmp(ListofALs,NameAL));
ELL=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=ELL;
NameAL='EM_L';id=find(strcmp(ListofALs,NameAL));
EML=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=EML;
NameAL='Center_Humerus_L';id=find(strcmp(ListofALs,NameAL));
Center_Humerus_L=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=Center_Humerus_L;

GHL=Center_Humerus_L;
Center_elbowL=(EML+ELL)/2;
%
axuHumerusL=zeros(3);
%Definition of Y
axuHumerusL(:,2)=GHL-Center_elbowL;
axuHumerusL(:,2)=axuHumerusL(:,2)/norm(axuHumerusL(:,2));
%
%Definition of X
dEL= EML-ELL;
axuHumerusL(:,1)=cross(axuHumerusL(:,2),dEL);
axuHumerusL(:,1)=axuHumerusL(:,1)/norm(axuHumerusL(:,1));
%
%Definition of Z
axuHumerusL(:,3)= cross(axuHumerusL(:,1),axuHumerusL(:,2));
axuHumerusL(:,3)= axuHumerusL(:,3)/norm(axuHumerusL(:,3));
%
Q=axuHumerusL;
Orig=GHL;

hold on;visu_axe(Q,Orig,200,'r');

%---local coordinates of bones meshes
ListOfBones=Arm_L.Bones;
for i=1:length(ListOfBones)
    v=Arm_L.Patch(i).vertices;
    f=Arm_L.Patch(i).faces;
    for j=1:size(v,1)
        v1=v(j,:)-Orig;
        v(j,:)=v1*Q;
    end
    Segment.Patch(i).vertices=v;
    Segment.Patch(i).faces=f;
end
        
%---local coordinates of joint centers
v1=Center_Humerus_L-Orig; Center_Humerus_L=v1*Q;
v1=Center_elbowL-Orig; Center_elbowL=v1*Q;


Segment.JointCenterProximal=[Orig, 1];
Segment.JointCenterDistal=[Center_elbowL, 1];
Segment.RamsisPointProximal='GSL';
Segment.RamsisPointDistal='GELL';
Segment.Toisb=[Q Orig'; 0,0,0,1];

end