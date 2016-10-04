function Input=loadAnthropoInputCSV(inputFile,CodeDir)
%
%
if nargin>=2
    addpath([CodeDir,filesep,'ToolsParam'])
    addpath([CodeDir,filesep,'ToolsDatabase'])
    addpath([CodeDir,filesep,'ToolsWP3'])
end
%
nHeadRows=0;

[Adata,Aheading]=myCSVread(inputFile,nHeadRows);
%
Input=struct;
%
for j=1:size(Adata,1)
    rowInput=Adata(j,:);
        Input=decodeRowInput(rowInput,Input);
end
%
checkInput(Input);
%
%
