function Segment=Segment_Skull(joint,ListofALs,model, ALs)

lmNames=model.Kinematic.(joint).ALs;
Center_atlanto_occipital_joint=xyzLM(ALs,lmNames{1}); 
Left_porion=xyzLM(ALs,lmNames{2}); 
Right_porion=xyzLM(ALs,lmNames{3}); 
Nasion=xyzLM(ALs,lmNames{4});
Right_jaw_angle=xyzLM(ALs,lmNames{5});
Left_jaw_angle=xyzLM(ALs,lmNames{6});

Mand_C = 0.5*(Right_jaw_angle+Left_jaw_angle);
Orig=Center_atlanto_occipital_joint;
%
axuRadiusL=zeros(3);
% Definition of Z
axuRadiusL(:,3)=Right_porion-Left_porion;
axuRadiusL(:,3)=axuRadiusL(:,3)/norm(axuRadiusL(:,3));
% Definition of X
axuRadiusL(:,1)= cross(Nasion - Right_porion, Nasion - Left_porion);
axuRadiusL(:,1)=axuRadiusL(:,1)/norm(axuRadiusL(:,1));
% Definition of Y
axuRadiusL(:,2)=cross(axuRadiusL(:,3),axuRadiusL(:,1));
axuRadiusL(:,2)=axuRadiusL(:,2)/norm(axuRadiusL(:,2));
%
Q=axuRadiusL;

v1=Mand_C-Orig; Mand_C=v1*Q;

Segment.JointCenterProximal=[Orig, 1];
Segment.JointCenterDistal=[Mand_C, 1];
Segment.PointProximal='Skull';
Segment.PointDistal='Mandible';
Segment.Toisb=[Q Orig'; 0,0,0,1];

end