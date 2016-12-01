function TransformationParam = readTransfoParamxls(TransformationParamPath)
% Returns a double array of all the postured spline parameters contained in
% the TransformationParamPath file. The column is the ID of the posture.

    [~,~,TransformationParamFile] = xlsread(TransformationParamPath);
    
    TransformationParam = zeros(size(TransformationParamFile,1)-2,size(TransformationParamFile,2)-1);
    for i=1:size(TransformationParamFile,1)-2
        for j=1:size(TransformationParamFile,2)-1
            TransformationParam(i,j) = TransformationParamFile{i+2,j+1};
        end
    end
    
end