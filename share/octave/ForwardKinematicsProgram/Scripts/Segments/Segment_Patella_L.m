function Segment=Segment_Patella_L(joint,jointS, model, ALs)

lmNames=model.Kinematic.(joint).ALs;

Ant_C=xyzLM(ALs,lmNames{9}); 
Lat=xyzLM(ALs,lmNames{6}); 
Med=xyzLM(ALs,lmNames{7});
Ant_Pr=xyzLM(ALs,lmNames{end});
Ant_Dist=xyzLM(ALs,lmNames{5});

axuPatellaL=zeros(3);

% Definition of Z
axuPatellaL(:,3)= -(Lat - Med);
axuPatellaL(:,3)=axuPatellaL(:,3)/norm(axuPatellaL(:,3));
%
% Definition of X
%
axuPatellaL(:,1)=cross(Ant_Pr-Ant_Dist,(Lat - Med));
axuPatellaL(:,1)=axuPatellaL(:,1)/norm(axuPatellaL(:,1));
%
% Definition of Y
axuPatellaL(:,2)=cross(axuPatellaL(:,3),axuPatellaL(:,1));
axuPatellaL(:,2)=axuPatellaL(:,2)/norm(axuPatellaL(:,2));

Q=axuPatellaL;
Orig=Ant_C;
%Orig=ICR;

Segment.JointCenterProximal=[Orig, 1];
Segment.JointCenterDistal=[Orig, 1];
Segment.PointProximal='PatelloFemoral_L';
Segment.PointDistal='';
Segment.Toisb=[Q Orig'; 0,0,0,1];

end