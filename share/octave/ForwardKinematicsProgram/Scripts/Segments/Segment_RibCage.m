function Segment=Segment_RibCage(joint,ListofALs,model, ALs)

lmNames=model.Kinematic.(joint).ALs;
SCL=xyzLM(ALs,lmNames{1}); 
SCR=xyzLM(ALs,lmNames{2}); 
T4=xyzLM(ALs,lmNames{3});
T10=xyzLM(ALs,lmNames{4});

axuSternum=zeros(3);

% Definition of Z
axuSternum(:,3)=(SCL-SCR);
axuSternum(:,3)=axuSternum(:,3)/norm(axuSternum(:,3));
%
% Definition of X
axuSternum(:,1)=cross((T4-T10),(SCL-SCR));
axuSternum(:,1)=axuSternum(:,1)/norm(axuSternum(:,1));
% Definition of Y
axuSternum(:,2)=cross(axuSternum(:,3),axuSternum(:,1));
axuSternum(:,2)=axuSternum(:,2)/norm(axuSternum(:,2));

Q=axuSternum;
Orig= T4;

%---local coordinates of joint centers
v1=SCL-Orig; SCL=v1*Q;
v1=SCR-Orig; SCR=v1*Q;

Segment.JointCenterProximal=[Orig, 1];
Segment.PointProximal='RibCage';
Segment.JointCenterDistal=[Orig, 1];
Segment.PointDistal='';
Segment.Toisb=[Q Orig'; 0,0,0,1];

end