function VisualizeSkeleton( CurrentListOfSegments,dim,ToG,Color )
%VisualizeSkeleton visualize the skeleton
%   
if nargin<4
    Color=[0 0 1]; % bleu by defaut
end

axis off;axis equal;
for iSeg=1:length(CurrentListOfSegments)
    SegName=CurrentListOfSegments{iSeg};
    JointName=dim.(SegName).RamsisPointProximal;
    To=ToG.(JointName);Q=To(1:3,1:3);t=To(1:3,4);
    mesh=dim.(SegName).Patch;
    for j=1:length(mesh)
        f=mesh(j).faces;
        v=mesh(j).vertices;
        for j=1:size(v,1)
            v1=v(j,:)*Q'+t'; %(Q*v(j,:)')'
            v(j,:)=v1;
        end
        hseg=patch('Faces',f,'Vertices',v);
        set(hseg,'facecolor',Color,'EdgeColor','none','facelighting','Gouraud');
    end    
end
    
end

