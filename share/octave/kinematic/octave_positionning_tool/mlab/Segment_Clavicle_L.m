function Segment=Segment_Clavicle_L(ListofALs,ALs,Clavicle_L)
%
k=0;
NameAL='AC_L';id=find(strcmp(ListofALs,NameAL));
ACL=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=ACL;
NameAL='SC_L';id=find(strcmp(ListofALs,NameAL));
SCL=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=SCL;
NameAL='VT08';id=find(strcmp(ListofALs,NameAL));
T8=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=T8;
NameAL='VC7';id=find(strcmp(ListofALs,NameAL));
C7=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=C7;
NameAL='Center_Humerus_L';id=find(strcmp(ListofALs,NameAL));
Center_Humerus_L=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=Center_Humerus_L;

axuClavicleL=zeros(3);

% Definition of Z
axuClavicleL(:,3)=ACL-SCL;
axuClavicleL(:,3)=axuClavicleL(:,3)/norm(axuClavicleL(:,3));
%
% Definition of X
axuClavicleL(:,1)=cross(axuClavicleL(:,3),C7-T8);
axuClavicleL(:,1)=axuClavicleL(:,1)/norm(axuClavicleL(:,1));
% Definition of Y
axuClavicleL(:,2)=cross(axuClavicleL(:,3),axuClavicleL(:,1));
axuClavicleL(:,2)=axuClavicleL(:,2)/norm(axuClavicleL(:,2));

Q=axuClavicleL;
Orig=SCL;

hold on;visu_axe(Q,Orig,200,'r');

%---local coordinates of bones meshes
ListOfBones=Clavicle_L.Bones;
for i=1:length(ListOfBones)
    v=Clavicle_L.Patch(i).vertices;
    f=Clavicle_L.Patch(i).faces;
    for j=1:size(v,1)
        v1=v(j,:)-Orig;
        v(j,:)=v1*Q;
    end
    Segment.Patch(i).vertices=v;
    Segment.Patch(i).faces=f;
end
        
%---local coordinates of joint centers
v1=Center_Humerus_L-Orig; Center_Humerus_L=v1*Q;

Segment.JointCenterProximal=[0,0,0,1];
Segment.JointCenterDistal=[Center_Humerus_L, 1];
Segment.RamsisPointProximal='GSBL';
Segment.RamsisPointDistal='GSL';
Segment.Toisb=[Q Orig'; 0,0,0,1];

end