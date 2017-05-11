function FormatFiles = ImportedLMsFormat(sbj)
Subject =  sbj;

%-- define path
Scripts = [cd('..'), '\'];
Path_Main = [pwd(),'\'];
cd(Scripts)
Path_In=[Path_Main 'Input\DataLMs\'];
addpath([Scripts 'Tools\']);

%--read landmarks
file = [Path_In, Subject,'_lm.csv'];
[temp,Aheading,A]=myCSVread(file,1,',');
   
for i = 1: size(temp,1)
    tmp = strsplit(temp{i,2},'_');
    if any(ismember(tmp, 'rib')) == 1
        temp{i,2} = 'RibCage';
    elseif any(ismember(tmp, 'fibula')) == 1
        temp{i,2} = strrep(temp{i,2}, 'fibula', 'tibia');
    elseif any(ismember(tmp, 'radius')) == 1
        temp{i,2} = strrep(temp{i,2},'radius', 'ulna');
    elseif any(ismember(tmp, 'hip')) == 1 || any(ismember(tmp, 'Sacrum')) == 1
        temp{i,2} = 'Pelvic_skeleton';
    end
end

file = strrep(file,'_lm','_LMsImport');
formatspec = '%s,%s,%f,%f,%f, \r\n';
fid = fopen(file,'w');
fprintf(fid, 'NAME, BONE, X, Y, Z, \r\n');
for i = 1:size(temp,1)
    writedata = {temp{i,1}, temp{i,2}, str2num(temp{i,3}), ...
        str2num(temp{i,4}), str2num(temp{i,5})};
    fprintf(fid, formatspec, writedata{:});
end
fclose('all');