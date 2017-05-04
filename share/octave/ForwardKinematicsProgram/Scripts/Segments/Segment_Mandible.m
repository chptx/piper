function Segment=Segment_Mandible(joint,ListofALs,model, ALs)

lmNames=model.Kinematic.(joint).ALs;
Right_jaw_angle=xyzLM(ALs,lmNames{1}); 
Left_jaw_angle=xyzLM(ALs,lmNames{2}); 
Inferior_crest_of_the_jaw=xyzLM(ALs,lmNames{3}); 
Incisive=xyzLM(ALs,lmNames{4});

Orig= 0.5*(Right_jaw_angle+Left_jaw_angle);
%
axuRadiusL=zeros(3);
% Definition of Z
axuRadiusL(:,3)=Right_jaw_angle-Left_jaw_angle;
axuRadiusL(:,3)=axuRadiusL(:,3)/norm(axuRadiusL(:,3));
% Definition of X
axuRadiusL(:,1)= cross(Incisive - Right_jaw_angle,Incisive - Left_jaw_angle);
axuRadiusL(:,1)=axuRadiusL(:,1)/norm(axuRadiusL(:,1));
% Definition of Y
axuRadiusL(:,2)=cross(axuRadiusL(:,3),axuRadiusL(:,1));
axuRadiusL(:,2)=axuRadiusL(:,2)/norm(axuRadiusL(:,2));
%
Q=axuRadiusL;

Segment.JointCenterProximal=[Orig, 1];
Segment.JointCenterDistal=[Orig, 1];
Segment.PointProximal='Mandible';
Segment.PointDistal='';
Segment.Toisb=[Q Orig'; 0,0,0,1];

end