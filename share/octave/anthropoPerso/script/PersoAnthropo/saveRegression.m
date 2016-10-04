function saveRegression(regression,fileName)
%
% save regression information in ascii file fileName
%
% saveRegression(regression,fileName)
%
[labelPRRun,approach,originalDatabase,XUheadings,YUheadings,...
    CUheadings,bin,sourceBin,Q,P,YU_mean,B,E,psig,sigQ,XU]=...
    dataRegression(regression);
%
Lvar={'labelPRRun','approach','originalDatabase','XUheadings',...
    'YUheadings','CUheadings','bin','sourceBin',...
    'Q','P','YU_mean','B','E','psig','sigQ','XU'};
%
fid=fopen(fileName,'w');
for j=1:length(Lvar)
    fid=fprintfRegression(fid,Lvar{j},eval(Lvar{j}),fileName);
    %
end
%
fclose(fid);
%
% -----------------------------------------------------------------------
%
function fid=fprintfRegression(fid,varName,varVal,fileName)
%
if ischar(varVal)
    fprintf(fid,'%s\n',strcat('VariableName:',varName));
    fprintf(fid,'%s %d\n','Size:',length(varVal));
    fprintf(fid,'%s %s\n','Type:','char');
    fprintf(fid,'%s\n',varVal);
end
%
if iscell(varVal)
    if ischar(varVal{1})
        fprintf(fid,'%s\n',strcat('VariableName:',varName));
        fprintf(fid,'%s %d\n','Size:',length(varVal));
        fprintf(fid,'%s %s\n','Type:','cellOfStrings');
        fprintf(fid,'%s %d\n','NumberCells:',length(varVal));
        for j=1:length(varVal)
            if ~ischar(varVal{j})
                error([varName,'- should be a cell variable of strings.'])
            end
            fprintf(fid,'%s %d \n','Size:',length(varVal{j}));
            fprintf(fid,'%s %s\n','Type:','char');
            fprintf(fid,'%s\n',varVal{j});
        end
    elseif isstruct(varVal{1})
        disp('Information about population bins is not saved...')
    end
end
%
if isnumeric(varVal)
    fprintf(fid,'%s\n',strcat('VariableName:',varName));
    fprintf(fid,'%s %d %d\n','Size:',size(varVal));
    fprintf(fid,'%s %s\n','Type:','numeric');
    % % %        fprintf(fid,'%s\n',varVal);
    fclose(fid);
    save(fileName,'varVal','-ascii','-append');
    fid=fopen(fileName,'a+');
    %
end
%
%
%