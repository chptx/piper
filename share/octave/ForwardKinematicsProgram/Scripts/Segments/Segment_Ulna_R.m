function Segment=Segment_Ulna_R(joint,ListofALs,model, ALs)
%
lmNames=model.Kinematic.(joint).ALs;
USR=xyzLM(ALs,lmNames{1}); 
RSR=xyzLM(ALs,lmNames{2}); 
ELR=xyzLM(ALs,lmNames{3}); 
EMR=xyzLM(ALs,lmNames{4});
Center_elbowR=(ELR+EMR)/2; 

axuRadiusR=zeros(3);
% Definition of Y
axuRadiusR(:,2)=ELR-RSR;
axuRadiusR(:,2)=axuRadiusR(:,2)/norm(axuRadiusR(:,2));
% Definition of X
axuRadiusR(:,1)=cross(USR-RSR,axuRadiusR(:,2)');
axuRadiusR(:,1)=axuRadiusR(:,1)/norm(axuRadiusR(:,1));
% Definition of Z
axuRadiusR(:,3)=cross(axuRadiusR(:,1),axuRadiusR(:,2));
axuRadiusR(:,3)=axuRadiusR(:,3)/norm(axuRadiusR(:,3));
%
%
Q=axuRadiusR;
Orig=Center_elbowR;

%---local coordinates of joint centers
v1=RSR-Orig; RSR=v1*Q;
v1=USR-Orig; USR=v1*Q;
        
Segment.JointCenterProximal=[Orig, 1];
Segment.JointCenterDistal=[(RSR+USR)/2, 1];
Segment.PointProximal='Elbow_R';
Segment.PointDistal='GHAR';
Segment.Toisb=[Q Orig'; 0,0,0,1];


end