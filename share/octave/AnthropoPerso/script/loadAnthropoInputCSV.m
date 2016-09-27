function Input=loadAnthropoInputCSV(inputFile)
%
%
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
