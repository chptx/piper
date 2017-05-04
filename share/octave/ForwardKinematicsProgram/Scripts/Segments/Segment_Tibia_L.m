function Segment=Segment_Tibia_L(joint,ListofALs,model, ALs)
%
lmNames=model.Kinematic.(joint).ALs;
MML=xyzLM(ALs,lmNames{1}); 
LML=xyzLM(ALs,lmNames{2}); 
MCL=xyzLM(ALs,lmNames{3}); 
LCL=xyzLM(ALs,lmNames{4}); 
FEML=xyzLM(ALs,lmNames{5}); 
FELL=xyzLM(ALs,lmNames{6}); 

Center_Knee_L=(FEML+FELL)/2;
axuTibiaL=zeros(3);
% Definition of Z
%  axuTibiaL(:,3)=MML-LML;
axuTibiaL(:,3)=LML-MML;
axuTibiaL(:,3)=axuTibiaL(:,3)/norm(axuTibiaL(:,3));
%
IML=(MML+LML)/2;
%
% Definition of X
[ICL]=(MCL+LCL)/2;
%  axuTibiaL(:,1)=-cross(MML-ICL,LML-ICL);
axuTibiaL(:,1)=cross(MML-ICL,LML-ICL);
axuTibiaL(:,1)=axuTibiaL(:,1)/norm(axuTibiaL(:,1));
% Definition of Y
axuTibiaL(:,2)=cross(axuTibiaL(:,3),axuTibiaL(:,1));
axuTibiaL(:,2)=axuTibiaL(:,2)/norm(axuTibiaL(:,2));
%

Q=axuTibiaL;
%Orig=ICL;
Orig=Center_Knee_L;

%---local coordinates of joint centers
v1=ICL-Orig; ICL=v1*Q;
v1=IML-Orig; IML=v1*Q;

Segment.JointCenterProximal=[Orig, 1];
Segment.JointCenterDistal=[IML, 1];
Segment.PointProximal='TibioFemoral_L';
Segment.PointDistal='Ankle_L';
Segment.Toisb=[Q Orig'; 0,0,0,1];

end