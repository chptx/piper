function    saveTxt(fichOut, saveValues);
%saveTxt.m Sauvegarde des donnees sous forme d'une structure 
%
%   ex: saveTxt(fichOut, saveValues);
%
%   Xuguang WANG, INRES, 12/01/2005
%
%   Implementation:
%       Matlab v6.5 r13
%   Toolboxes:
%       general
%   Historique des revisions majeures:
%       Rev1.0_12/01/2005 : creation

if(nargin<2),   help saveTxt;   return, end,

fid=fopen(fichOut,'w');
if(fid<=0), disp(['pb d ecriture du fichier :',fichOut]), return, end,

colName=fieldnames(saveValues);nc=size(colName,1);

for ic=1:(nc-1)
    fprintf(fid,'%s,',colName{ic});
end
fprintf(fid,'%s\n',colName{nc});

nVals=length(saveValues);
for il=1:nVals
    for ic=1:(nc-1)
        if isnumeric(saveValues(il).(colName{ic}))
            tmp=num2str(saveValues(il).(colName{ic}));
            fprintf(fid,'%s,',tmp); clear tmp;
        else
            fprintf(fid,'%s,',char(saveValues(il).(colName{ic})));
        end
    end
    if isnumeric(saveValues(il).(colName{nc}))
        tmp=num2str(saveValues(il).(colName{nc}));
        fprintf(fid,'%s\n',tmp); clear tmp;
    else
        fprintf(fid,'%s\n',char(saveValues(il).(colName{nc})));
    end
end

fclose(fid);
return,
