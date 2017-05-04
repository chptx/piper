function angles=UpdatePosture(CurrentListOfSegments,angles,Skeleton,Q0)
%UpdatePosture.m update posture from local coordinate systems
%

r2d=180/pi;
for iSeg=1:length(CurrentListOfSegments)
    SegName=CurrentListOfSegments{iSeg};
    JointName=Skeleton.(SegName).PointProximal;
    Q=Skeleton.(SegName).Toisb(1:3,1:3); t=Skeleton.(SegName).Toisb(1:3,4);

    if strcmp(JointName,'ROOT')
        angles.ROOT.x=t(1);angles.ROOT.y=t(2);angles.ROOT.z=t(3);
    end
    R=Q0'*Q;ang=weuler(R)*r2d;
    angles.(JointName).rx=ang(3);angles.(JointName).ry=ang(2);angles.(JointName).rz=ang(1);
    Q0=Q;
end 
end