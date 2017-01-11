function angrmr=UpdatePosture(CurrentListOfSegments,angrmr,Skeleton,Q0)
%UpdatePosture.m update posture from local coordinate systems
%
% angrmr=UpdatePosture(CurrentListOfSegments,angrmr,Skeleton,Q0)
%
r2d=180/pi;
for iSeg=1:length(CurrentListOfSegments)
    SegName=CurrentListOfSegments{iSeg};
    JointName=Skeleton.(SegName).RamsisPointProximal;
    Q=Skeleton.(SegName).Toisb(1:3,1:3); t=Skeleton.(SegName).Toisb(1:3,4);
    %if strcmp(SegName,'Pelvis') Q_pelvis=Q; end;
    if strcmp(JointName,'GHZ')
        angrmr.GHZ.x=t(1);angrmr.GHZ.y=t(2);angrmr.GHZ.z=t(3);
    end
    R=Q0'*Q;ang=rotro2eu('YXZ',R)*r2d;
    angrmr.(JointName).rx=ang(2);angrmr.(JointName).ry=ang(1);angrmr.(JointName).rz=ang(3);
    Q0=Q;
end 

end