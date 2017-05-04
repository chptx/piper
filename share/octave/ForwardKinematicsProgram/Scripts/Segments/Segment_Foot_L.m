function Segment=Segment_Foot_L(joint,ListofALs,model, ALs)

lmNames=model.Kinematic.(joint).ALs;
MML=xyzLM(ALs,lmNames{1}); 
LML=xyzLM(ALs,lmNames{2}); 
MCL=xyzLM(ALs,lmNames{3}); 
LCL=xyzLM(ALs,lmNames{4}); 

axuTibiaL=zeros(3);
% Definition of Z
axuTibiaL(:,3)= (LML-MML);
axuTibiaL(:,3)=axuTibiaL(:,3)/norm(axuTibiaL(:,3));
%
IML=(MML+LML)/2;
Center_Ankle_L=IML;

%
% Definition of X
ICL=(MCL+LCL)/2;
%
axuTibiaL(:,1)=-cross(LML-ICL,MML-ICL);
axuTibiaL(:,1)=axuTibiaL(:,1)/norm(axuTibiaL(:,1));
%
% Definition of Y
axuTibiaL(:,2)=cross(axuTibiaL(:,3),axuTibiaL(:,1));
axuTibiaL(:,2)=axuTibiaL(:,2)/norm(axuTibiaL(:,2));

Q=axuTibiaL;
%Orig=ICR;
Orig=Center_Ankle_L;

%---local coordinates of joint centers
v1=ICL-Orig; ICL=v1*Q;
v1=IML-Orig; IML=v1*Q;

Segment.JointCenterProximal=[Orig, 1];
Segment.JointCenterDistal=[IML, 1];
Segment.PointProximal='Ankle_L';
Segment.PointDistal='';
Segment.Toisb=[Q Orig'; 0,0,0,1];

end