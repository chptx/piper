function LMs=LandMarksPosition(dim,ske,ToG,file)
%LandMarksPosition.m calculate the position of the landmarks
%   
%   Xuguang WANG, IFSTTAR/UCBL
%

%list of landmarks
ListLMs={dim.Marker.Name};
formatspec = '%s,%s,%f,%f,%f,%f,%f,%f,\r\n';
fileID = fopen(file,'w');
fprintf (fileID, 'Landmark,Segment,LCS_x,LCS_y,LCS_z,GCS_x,GCS_y,GCS_z, \r\n');
for i=1:length(ListLMs)
    SegName=dim.Marker(i).ShortBodyName;
    JointName=ske.(SegName).PointProximal;
    To=ToG.(JointName);Q=To(1:3,1:3);t=To(1:3,4);
    v=dim.Marker(i).LocalPosition;
    v1=v*Q'+t'; 
    LMs(i).Name=ListLMs{i};
    LMs(i).BodyName=dim.Marker(i).BodyName;
    LMs(i).LCS_x=v(1);LMs(i).LCS_y=v(2);LMs(i).LCS_z=v(3);
    LMs(i).GCS_x=v1(1);LMs(i).GCS_y=v1(2);LMs(i).GCS_z=v1(3);
    temp = {LMs(i).Name,  LMs(i).BodyName, LMs(i).LCS_x, LMs(i).LCS_y, LMs(i).LCS_z, ...
        LMs(i).GCS_x, LMs(i).GCS_y, LMs(i).GCS_z};
    fprintf (fileID, formatspec, temp{:});
end
fclose('all');    
end