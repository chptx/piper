function Segment=Segment_Femur_R(joint,ListofALs,model, ALs)


lmNames=model.Kinematic.(joint).ALs;
FEMR=xyzLM(ALs,lmNames{1}); 
FELR=xyzLM(ALs,lmNames{2}); 
Center_Hip_R=xyzLM(ALs,lmNames{3}); 
%
%disp centre_hipR
axuFemurR=zeros(3);

Center_Knee_R=(FEMR+FELR)/2;
%
%Definition of Y
axuFemurR(:,2)=Center_Hip_R-Center_Knee_R;
axuFemurR(:,2)=axuFemurR(:,2)/norm(axuFemurR(:,2));
%Definition of X
axuFemurR(:,1)= cross(axuFemurR(:,2),(FELR-FEMR)');
axuFemurR(:,1)= axuFemurR(:,1)/norm(axuFemurR(:,1));
%Definition of Z
axuFemurR(:,3)=cross(axuFemurR(:,1),axuFemurR(:,2));
axuFemurR(:,3)=axuFemurR(:,3)/norm(axuFemurR(:,3));

Orig=Center_Hip_R;
Q=axuFemurR;

%---local coordinates of joint centers
v1=Center_Hip_R-Orig; Center_Hip_R=v1*Q;
v1=Center_Knee_R-Orig; Center_Knee_R=v1*Q;

Segment.JointCenterProximal=[Orig, 1];
Segment.JointCenterDistal=[Center_Knee_R, 1];
Segment.PointProximal='Hip_R';
Segment.PointDistal='TibioFemoral_R';
Segment.Toisb=[Q Orig'; 0,0,0,1];

end