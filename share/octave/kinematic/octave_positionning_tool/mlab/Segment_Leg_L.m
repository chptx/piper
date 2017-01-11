function Segment=Segment_Leg_L(ListofALs,ALs,Leg_L)
%
k=0;
%extraction of ALs of the left tibia
NameAL='MM_L';id=find(strcmp(ListofALs,NameAL));
MML=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=MML;
NameAL='LM_L';id=find(strcmp(ListofALs,NameAL));
LML=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=LML;
NameAL='MC_L';id=find(strcmp(ListofALs,NameAL));
MCL=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=MCL;
NameAL='LC_L';id=find(strcmp(ListofALs,NameAL));
LCL=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=LCL;

NameAL='FEL_L'; id=find(strcmp(ListofALs,NameAL));
FELL=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1; TabLM(k).Name=NameAL; TabLM(k).Data=FELL;
NameAL='FEM_L';id=find(strcmp(ListofALs,NameAL));
FEML=[ALs(id).X ALs(id).Y ALs(id).Z];
Center_Knee_L=(FEML+FELL)/2;

axuTibiaL=zeros(3);
% Definition of Z
axuTibiaL(:,3)=MML-LML;
axuTibiaL(:,3)=axuTibiaL(:,3)/norm(axuTibiaL(:,3));
%
IML=(MML+LML)/2;
%
% Definition of X
[ICL]=(MCL+LCL)/2;
axuTibiaL(:,1)=cross(MML-ICL,LML-ICL);
axuTibiaL(:,1)=axuTibiaL(:,1)/norm(axuTibiaL(:,1));
% Definition of Y
axuTibiaL(:,2)=cross(axuTibiaL(:,3),axuTibiaL(:,1));
axuTibiaL(:,2)=axuTibiaL(:,2)/norm(axuTibiaL(:,2));
%

Q=axuTibiaL;
%Orig=ICL;
Orig=Center_Knee_L;

hold on;visu_axe(Q,Orig,200,'r');

%---local coordinates of bones meshes
ListOfBones=Leg_L.Bones;
for i=1:length(ListOfBones)
    v=Leg_L.Patch(i).vertices;
    f=Leg_L.Patch(i).faces;
    for j=1:size(v,1)
        v1=v(j,:)-Orig;
        v(j,:)=v1*Q;
    end
    Segment.Patch(i).vertices=v;
    Segment.Patch(i).faces=f;
end
    
%---local coordinates of joint centers
v1=ICL-Orig; ICL=v1*Q;
v1=IML-Orig; IML=v1*Q;

Segment.JointCenterProximal=[Orig, 1];
Segment.JointCenterDistal=[IML, 1];
Segment.RamsisPointProximal='GKNL';
Segment.RamsisPointDistal='GSPL';
Segment.Toisb=[Q Orig'; 0,0,0,1];

end