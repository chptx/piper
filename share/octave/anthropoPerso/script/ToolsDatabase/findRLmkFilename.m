function filename=findRLmkFilename(databaseDir)
%
% filename=findRLmkFilename(databaseDir);
%
% Retrieve the name of the landmark reference file (with relative path).
%
% Input: databaseDir, database diretory (with relative path)
%
% C.Lecomte, Oct.2015
% EU FP7 PIPER project
%
if nargin<1
    databaseDir=paramPerso('databaseDir');
end
%
referenceDir=[databaseDir,filesep,'DataReference'];
%
D=dir(referenceDir);
%
found=0;
for j=1:length(D)
    filenameTest=D(j).name;
    if strfind(filenameTest,'Piper_WP2_Data_Reference_Landmarks')==1
        if strfind(filenameTest,'.csv')
            if found
               warning('There appears to be two landmark reference files...')
            else
                found=1;
                filename=filenameTest;
            end
        end
    end
end
%
%
%