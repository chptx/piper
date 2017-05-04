function Segment=Segment_Clavicle_R(joint,ListofALs,model, ALs)
%
lmNames=model.Kinematic.(joint).ALs;
ACR=xyzLM(ALs,lmNames{1}); 
SCR=xyzLM(ALs,lmNames{2}); 
T8=xyzLM(ALs,lmNames{3});
C7=xyzLM(ALs,lmNames{4});
Center_Humerus_R=xyzLM(ALs,lmNames{5});

axuClavicleR=zeros(3);
% Definition of Z
axuClavicleR(:,3)=ACR-SCR;
axuClavicleR(:,3)=axuClavicleR(:,3)/norm(axuClavicleR(:,3));
% Definition of X
axuClavicleR(:,1)=cross(axuClavicleR(:,3),(C7-T8)');
axuClavicleR(:,1)=axuClavicleR(:,1)/norm(axuClavicleR(:,1));

% Definition of Y
axuClavicleR(:,2)=cross(axuClavicleR(:,3),axuClavicleR(:,1));
axuClavicleR(:,2)=axuClavicleR(:,2)/norm(axuClavicleR(:,2));

%
Q=axuClavicleR;
Orig=SCR;

%---local coordinates of joint centers
v1=Center_Humerus_R-Orig; Center_Humerus_R=v1*Q;

Segment.JointCenterProximal=[Orig, 1];
Segment.JointCenterDistal=[Center_Humerus_R, 1];
Segment.PointProximal='ClavicleJ_R';
Segment.PointDistal='Shoulder_R';
Segment.Toisb=[Q Orig'; 0,0,0,1];

end