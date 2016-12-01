function writefile(filename,A)
% Writes a file based on a cell A.
    fileID = fopen(filename,'w');
    for i=1:size(A,1)
        if(iscell(A{i}))
            for j=1:size(A{i},2)
                fprintf(fileID,'%s ',A{i}{j});
            end
        else
            fprintf(fileID,'%s ',A{i});
        end
        fprintf(fileID,'\n');
    end
    fclose(fileID);
    
end