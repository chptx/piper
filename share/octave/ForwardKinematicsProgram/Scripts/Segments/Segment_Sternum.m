function Segment=Segment_Sternum(joint,ListofALs,model, ALs)

lmNames=model.Kinematic.(joint).ALs;
SCL=xyzLM(ALs,lmNames{1}); 
SCR=xyzLM(ALs,lmNames{2}); 
T4=xyzLM(ALs,lmNames{3});
T10=xyzLM(ALs,lmNames{4});
LStJ=xyzLM(ALs,lmNames{5});
RStJ=xyzLM(ALs,lmNames{6});
XP=xyzLM(ALs,lmNames{7});
JN=xyzLM(ALs,lmNames{8});

axuSternum=zeros(3);

% Definition of Z
axuSternum(:,3)=(LStJ-RStJ);
% axuSternum(:,3)=(SCL-SCR);
axuSternum(:,3)=axuSternum(:,3)/norm(axuSternum(:,3));
%
% Definition of X
axuSternum(:,1)=cross((XP-JN),(LStJ-RStJ));
% axuSternum(:,1)=cross((T4-T10),(SCL-SCR));
axuSternum(:,1)=axuSternum(:,1)/norm(axuSternum(:,1));
% Definition of Y
axuSternum(:,2)=cross(axuSternum(:,3),axuSternum(:,1));
axuSternum(:,2)=axuSternum(:,2)/norm(axuSternum(:,2));

Q=axuSternum;
% Orig= 0.5*(SCL+SCR);
Orig= SCL;

%---local coordinates of joint centers
v1=SCL-Orig; SCL=v1*Q;
v1=SCR-Orig; SCR=v1*Q;

Segment.JointCenterProximal=[Orig, 1];
Segment.PointProximal='Sternoclavicular';
Segment.JointCenterDistal=[Orig, 1];
Segment.PointDistal='';
Segment.Toisb=[Q Orig'; 0,0,0,1];

end