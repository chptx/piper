function Segment = Segment_Pelvis(joint,jointS, model, ALs)
%Segment_Pelvis defines
%   - the BCS of the pelvis
%   - proximal and distal points in the BCS
%
body=model.Kinematic.(joint).BodyName;
lmNames=model.Kinematic.(joint).ALs;
lmNamesS=model.Kinematic.(jointS).ALs;
tmp=xyzLM(ALs,lmNamesS{3});
if isstruct(tmp)
    center_endplate_down_L5=tmp.center;
else
    center_endplate_down_L5=tmp;
end

Center_Hip_R=xyzLM(ALs,lmNames{1});
Center_Hip_L=xyzLM(ALs,lmNames{2});
Center_Vertebra_L5=xyzLM(ALs,lmNames{3});

Q = BCS_Pelvis(Center_Hip_R, Center_Hip_L,Center_Vertebra_L5);
Orig=(Center_Hip_R+Center_Hip_L)/2;
%-- local coordinates of other points
v1=Center_Hip_L-Orig; Center_Hip_L=v1*Q;
v1=Center_Hip_R-Orig; Center_Hip_R=v1*Q;
v1=Center_Vertebra_L5-Orig; Center_Vertebra_L5=v1*Q;

Segment.JointCenterProximal=[Orig, 1];
Segment.JointCenterDistal=[Center_Hip_R, 1];
Segment.JointCenterDistal2=[Center_Hip_L, 1];
Segment.JointCenterDistal3=[Center_Vertebra_L5, 1];
Segment.PointProximal=joint;
Segment.PointDistal='Hip_R';
Segment.PointDistal2='Hip_L';
Segment.PointDistal3=jointS;
Segment.Toisb=[Q(:,1) Q(:,2) Q(:,3) Orig';
    0  0  0    1];

end