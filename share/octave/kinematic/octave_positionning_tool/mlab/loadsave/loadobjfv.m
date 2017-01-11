%loadobjfv charge une structure fv (faces/vertices) en format obj
%usage : loadobjfv(file);
%XYao
function [V,F,VC]=loadobjfv(file) % à modifier avec/sans vertex couleur
cellCsv = textread(file,'%s','delimiter','\n','whitespace',''); %read *.obj
cellCsv=strtrim(cellCsv);

if strmatch('#',cellCsv)
    cellCsv=cellCsv(setdiff(1:length(cellCsv),strmatch('#',cellCsv))');
end
d1=strmatch('v',cellCsv);
d2=strmatch('f',cellCsv);
NV=length(d1);
NF=length(d2);
V=strrep(cellCsv(d1),'v','');
V=strrep(V,',','.');
F=strrep(cellCsv(d2),'f','');

Nspace=length(strfind(V{1},' '));
V=reshape(str2num([V{:}]),Nspace,NV)';
if ~isempty(F)
    F=reshape(str2num([F{:}]),3,NF)';
end
if Nspace==6 %avec vertex couleur
    VC=V(:,4:6);
    V=V(:,1:3);
else %sans vertex couleur
    VC=[];
end




