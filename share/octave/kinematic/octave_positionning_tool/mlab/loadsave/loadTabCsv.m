function    Tab=loadTabCsv(fichIn,Header,delim,succ);
%loadTabCsv.m lecture d'un fichier sous format d'un tableau
%   avec la première ligne indiquant les noms de variables. Il
%   retourne les donnees sous forme de structure avec les noms 
%   de variables comme nom de champ
%
%   ex: Tab=loadTabCsv(fichIn);
%
%   Xuguang WANG, INRES, 8/10/2007
%
%   Implementation:
%       Matlab v6.5 r13
%   Toolboxes:
%       general
%   Historique des revisions majeures:
%       Rev1.0_8/10/2007 : creation

if(nargin<1),   help loadTabCsv;   return, end,
if nargin<2, Header=0; end
if nargin<3, delim=','; end
if nargin<4, succ=1; end

data=loadTxt(fichIn,Header,delim,succ);

%---récupérer les noms des colonnes qui sont dans la première ligne
for ic=1:size(data,2)
    colName(ic)=data(1,ic);
end

for il=2:size(data,1)
    for ic=1:size(data,2)
        tmpCell=data(il,ic);
        if isempty(tmpCell{1})
            Tab(il-1).(colName{ic})=[];
        else
            tmpStr=data{il,ic};tmpNum=str2num(tmpStr);
            if isempty(tmpNum)
                %Tab.(colName{ic})(il-1)=tmpCell;
                Tab(il-1).(colName{ic})=tmpStr;
            else
                %Tab.(colName{ic})(il-1)=tmpNum;
                Tab(il-1).(colName{ic})=tmpNum;
            end
        end
    end
end
        
return,
