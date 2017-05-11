function Segment=Segment_Femur_L(joint,ListofALs,model, ALs)

lmNames=model.Kinematic.(joint).ALs;
FEML=xyzLM(ALs,lmNames{1}); 
FELL=xyzLM(ALs,lmNames{2}); 
Center_Hip_L=xyzLM(ALs,lmNames{3}); 
% Center_Patella_L = xyzLM(ALs,lmNames{4}); %Posterior
Center_Patella_L = xyzLM(ALs,lmNames{5}); %Anterior
axuFemurL=zeros(3);
%
Center_Knee_L=(FEML+FELL)/2;
%Definition of Y
axuFemurL(:,2)=Center_Hip_L-(FEML+FELL)/2;
axuFemurL(:,2)=axuFemurL(:,2)/norm(axuFemurL(:,2));
%Definition of X
axuFemurL(:,1)= cross(axuFemurL(:,2),(FEML-FELL)');
axuFemurL(:,1)= axuFemurL(:,1)/norm(axuFemurL(:,1));
%Definition of Z
axuFemurL(:,3)=cross(axuFemurL(:,1),axuFemurL(:,2));
axuFemurL(:,3)=axuFemurL(:,3)/norm(axuFemurL(:,3));

Orig=Center_Hip_L;
Q=axuFemurL;

%---local coordinates of joint centers
v1=Center_Hip_L-Orig; Center_Hip_L=v1*Q;
v1=Center_Knee_L-Orig; Center_Knee_L=v1*Q;
v1=Center_Patella_L-Orig; Center_Patella_L=v1*Q;

Segment.JointCenterProximal=[Orig, 1];
Segment.JointCenterDistal=[Center_Knee_L, 1];
Segment.JointCenterDistal2=[Center_Patella_L, 1];
Segment.PointProximal='Hip_L';
Segment.PointDistal='TibioFemoral_L';
Segment.PointDistal2='PatelloFemoral_L';
Segment.Toisb=[Q Orig'; 0,0,0,1];

end