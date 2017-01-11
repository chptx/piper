function Segment=Segment_Clavicle_R(ListofALs,ALs,Clavicle_R)
%
k=0;


NameAL='AC_R';id=find(strcmp(ListofALs,NameAL));
ACR=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=ACR;
NameAL='SC_R';id=find(strcmp(ListofALs,NameAL));
SCR=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=SCR;
NameAL='VT08';id=find(strcmp(ListofALs,NameAL));
T8=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=T8;
NameAL='VC7';id=find(strcmp(ListofALs,NameAL));
C7=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=C7;
NameAL='Center_Humerus_R';id=find(strcmp(ListofALs,NameAL));
Center_Humerus_R=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=Center_Humerus_R;

axuClavicleR=zeros(3);
% Definition of Z
axuClavicleR(:,3)=ACR-SCR;
axuClavicleR(:,3)=axuClavicleR(:,3)/norm(axuClavicleR(:,3));
% Definition of X
axuClavicleR(:,1)=cross(axuClavicleR(:,3),C7-T8);
axuClavicleR(:,1)=axuClavicleR(:,1)/norm(axuClavicleR(:,1));

% Definition of Y
axuClavicleR(:,2)=cross(axuClavicleR(:,3),axuClavicleR(:,1));
axuClavicleR(:,2)=axuClavicleR(:,2)/norm(axuClavicleR(:,2));

%
Q=axuClavicleR;
Orig=SCR;

hold on;visu_axe(Q,Orig,200,'r');


%---local coordinates of bones meshes
ListOfBones=Clavicle_R.Bones;
for i=1:length(ListOfBones)
    v=Clavicle_R.Patch(i).vertices;
    f=Clavicle_R.Patch(i).faces;
    for j=1:size(v,1)
        v1=v(j,:)-Orig;
        v(j,:)=v1*Q;
    end
    Segment.Patch(i).vertices=v;
    Segment.Patch(i).faces=f;
end
    
%---local coordinates of joint centers
v1=Center_Humerus_R-Orig; Center_Humerus_R=v1*Q;

Segment.JointCenterProximal=[Orig, 1];
Segment.JointCenterDistal=[Center_Humerus_R, 1];
Segment.RamsisPointProximal='GSBR';
Segment.RamsisPointDistal='GSR';
Segment.Toisb=[Q Orig'; 0,0,0,1];

end