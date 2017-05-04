function Segment=Segment_Humerus_R(joint,ListofALs,model, ALs)

lmNames=model.Kinematic.(joint).ALs;
EMR=xyzLM(ALs,lmNames{1});
ELR=xyzLM(ALs,lmNames{2});
Center_Humerus_R=xyzLM(ALs,lmNames{3});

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
axuHumerusR(:,1)=cross(axuHumerusR(:,2),dER');
axuHumerusR(:,1)=axuHumerusR(:,1)/norm(axuHumerusR(:,1));
%
%Definition of Z
axuHumerusR(:,3)= cross(axuHumerusR(:,1),axuHumerusR(:,2));
axuHumerusR(:,3)= axuHumerusR(:,3)/norm(axuHumerusR(:,3));
%
Q=axuHumerusR;
Orig=Center_Humerus_R;

%---local coordinates of joint centers
v1=Center_Humerus_R-Orig; Center_Humerus_R=v1*Q;
v1=Center_elbowR-Orig; Center_elbowR=v1*Q;

Segment.JointCenterProximal=[Orig, 1];
Segment.JointCenterDistal=[Center_elbowR, 1];
Segment.PointProximal='Shoulder_R';
Segment.PointDistal='Elbow_R';
Segment.Toisb=[Q Orig'; 0,0,0,1];

end