function Segment=Segment_Ulna_L(joint,ListofALs,model, ALs)

lmNames=model.Kinematic.(joint).ALs;
USL=xyzLM(ALs,lmNames{1}); 
RSL=xyzLM(ALs,lmNames{2}); 
ELL=xyzLM(ALs,lmNames{3}); 
EML=xyzLM(ALs,lmNames{4});

Center_elbowL=(ELL+EML)/2; 
%
axuRadiusL=zeros(3);
% Definition of Y
axuRadiusL(:,2)=ELL-RSL;
axuRadiusL(:,2)=axuRadiusL(:,2)/norm(axuRadiusL(:,2));
% Definition of X
axuRadiusL(:,1)=cross(RSL-USL,axuRadiusL(:,2)');
axuRadiusL(:,1)=axuRadiusL(:,1)/norm(axuRadiusL(:,1));
% Definition of Z
axuRadiusL(:,3)=cross(axuRadiusL(:,1),axuRadiusL(:,2));
axuRadiusL(:,3)=axuRadiusL(:,3)/norm(axuRadiusL(:,3));
%
Q=axuRadiusL;
Orig=Center_elbowL;

v1=RSL-Orig; RSL=v1*Q;
v1=USL-Orig; USL=v1*Q;

Segment.JointCenterProximal=[Orig, 1];
Segment.JointCenterDistal=[(RSL+USL)/2, 1];
Segment.PointProximal='Elbow_L';
Segment.PointDistal='GHAL';
Segment.Toisb=[Q Orig'; 0,0,0,1];

end