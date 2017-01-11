function Segment=Segment_Spine1(ListofALs,ALs,Leg_R)

k=0;
NameAL='MM_R';id=find(strcmp(ListofALs,NameAL));
MMR=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=MMR;
NameAL='LM_R';id=find(strcmp(ListofALs,NameAL));
LMR=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=LMR;
NameAL='MC_R';id=find(strcmp(ListofALs,NameAL));
MCR=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=MCR;
NameAL='LC_R';id=find(strcmp(ListofALs,NameAL));
LCR=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=LCR;

NameAL='FEL_R';id=find(strcmp(ListofALs,NameAL));
FELR=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=FELR;
NameAL='FEM_R';id=find(strcmp(ListofALs,NameAL));
FEMR=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=FEMR;

Center_Knee_R=(FEMR+FELR)/2;



axuTibiaR=zeros(3);
% Definition of Z
axuTibiaR(:,3)=LMR-MMR;
axuTibiaR(:,3)=axuTibiaR(:,3)/norm(axuTibiaR(:,3));
%
IMR=(MMR+LMR)/2;
%
% Definition of X
ICR=(MCR+LCR)/2;
%
axuTibiaR(:,1)=cross(LMR-ICR,MMR-ICR);
axuTibiaR(:,1)=axuTibiaR(:,1)/norm(axuTibiaR(:,1));
%
% Definition of Y
axuTibiaR(:,2)=cross(axuTibiaR(:,3),axuTibiaR(:,1));
axuTibiaR(:,2)=axuTibiaR(:,2)/norm(axuTibiaR(:,2));

Q=axuTibiaR;
%Orig=ICR;
Orig=Center_Knee_R;

hold on; visu_axe(Q,Orig,200,'r');

%---local coordinates of bones meshes
ListOfBones=Leg_R.Bones;
for i=1:length(ListOfBones)
    v=Leg_R.Patch(i).vertices;
    f=Leg_R.Patch(i).faces;
    for j=1:size(v,1)
        v1=v(j,:)-Orig;
        v(j,:)=v1*Q;
    end
    Segment.Patch(i).vertices=v;
    Segment.Patch(i).faces=f;
end

%---local coordinates of joint centers
v1=ICR-Orig; ICR=v1*Q;
v1=IMR-Orig; IMR=v1*Q;

Segment.JointCenterProximal=[Orig, 1];
Segment.JointCenterDistal=[IMR, 1];
Segment.RamsisPointProximal='GKNR';
Segment.RamsisPointDistal='GSPR';
Segment.Toisb=[Q Orig'; 0,0,0,1];

end