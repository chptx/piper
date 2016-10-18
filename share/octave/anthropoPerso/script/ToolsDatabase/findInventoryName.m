function inventoryName=findInventoryName(databaseDir,datasetName)
%
% inventoryName=findInventoryName(databaseDir,datasetName);
%
% Retrieve the inventory name (with relative path) of a dataset.
%
% C.Lecomte, Oct.2015
% EU FP7 PIPER project
%
fid=fopen([databaseDir,filesep,'listDatasetsFiles.txt']);
endFile=0;
found=0;
while ~endFile
    tline = fgetl(fid);
    if ~ischar(tline), 
        endFile=1;
    else
        if strfind(tline,datasetName)
            if found
                warning('The same datasetName was found twice in the database')
            else
                found=1;
                inventoryName=tline;
            end
        end
    end
end
fclose(fid);
%
%
%