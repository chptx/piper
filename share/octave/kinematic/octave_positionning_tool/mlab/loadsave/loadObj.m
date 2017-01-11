function [fv,VC] = loadobj(file)
cellCsv = textread(file,'%s','delimiter','\n','whitespace',''); % nombre de lignes, read *.obj
cellCsv = strtrim(cellCsv);

if strmatch('#',cellCsv)
    cellCsv = cellCsv(setdiff(1:length(cellCsv),strmatch('#',cellCsv))');
end

d1 = strmatch('v',cellCsv);
d2 = strmatch('f',cellCsv);
NV = length(d1); %number of vertices
NF = length(d2); %number of faces
V = strrep(cellCsv(d1),'v','');
V = strrep(V,',','.');
F = strrep(cellCsv(d2),'f','');

Nspace = length(strfind(V{1},' '));
V = reshape(str2num([V{:}]),Nspace,NV)';
if ~isempty(F)
    F = reshape(str2num([F{:}]),3,NF)';
end

if Nspace==6 %avec vertex couleur
    VC=V(:,4:6);
    V=V(:,1:3);
else %sans vertex couleur
    VC=[];
end

fv = struct('faces',F,'vertices',V);
% fv = reducepatch(fv,1);
end