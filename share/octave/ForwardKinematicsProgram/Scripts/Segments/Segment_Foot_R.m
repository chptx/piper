function Segment=Segment_Foot_R(joint,ListofALs,model, ALs)

lmNames=model.Kinematic.(joint).ALs;
MMR=xyzLM(ALs,lmNames{1}); 
LMR=xyzLM(ALs,lmNames{2}); 
MCR=xyzLM(ALs,lmNames{3}); 
LCR=xyzLM(ALs,lmNames{4}); 

axuTibiaR=zeros(3);
% Definition of Z
axuTibiaR(:,3)=LMR-MMR;
axuTibiaR(:,3)=axuTibiaR(:,3)/norm(axuTibiaR(:,3));
%
IMR=(MMR+LMR)/2;
Center_Ankle_R=IMR;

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
Orig=Center_Ankle_R;

%---local coordinates of joint centers
v1=ICR-Orig; ICR=v1*Q;
v1=IMR-Orig; IMR=v1*Q;

Segment.JointCenterProximal=[Orig, 1];
Segment.JointCenterDistal=[IMR, 1];
Segment.PointProximal='Ankle_R';
Segment.PointDistal='';
Segment.Toisb=[Q Orig'; 0,0,0,1];

end