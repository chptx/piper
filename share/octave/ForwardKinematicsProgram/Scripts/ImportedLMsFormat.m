function FormatFiles = ImportedLMsFormat(sbj)
Subject =  sbj;

%-- define path
Scripts = [cd('..'), '\'];
Path_Main = [pwd(),'\'];
cd(Scripts)
Path_In=[Path_Main 'Input\DataLMs\'];

%--read landmarks
file = [Path_In, Subject,'_lm.csv'];
formatspec = '%s%s%f%f%f';
fid = fopen(file);
temp = textscan(fid, formatspec, 'Delimiter',',','HeaderLines',1);
fclose('all');

for i = 1: size(temp{1,2},1)
    tmp = strsplit(temp{1,2}{i,1},'_');
    if any(ismember(tmp, 'rib')) == 1
        temp{1,2}{i,1} = 'RibCage';
    elseif any(ismember(tmp, 'fibula')) == 1
        temp{1,2}{i,1} = strrep(temp{1,2}{i,1}, 'fibula', 'tibia');
    elseif any(ismember(tmp, 'radius')) == 1
        temp{1,2}{i,1} = strrep(temp{1,2}{i,1},'radius', 'ulna');
    elseif any(ismember(tmp, 'hip')) == 1 || any(ismember(tmp, 'Sacrum')) == 1
        temp{1,2}{i,1} = 'Pelvic_skeleton';
    end
end
ALs=struct('NAME', temp{1,1},  'BONE', temp{1,2}, 'X', num2cell(temp{1,3}),...
    'Y', num2cell(temp{1,4}),'Z', num2cell(temp{1,5}));

file = strrep(file,'_lm','_LMsImport');
formatspec = '%s,%s,%f,%f,%f, \r\n';
fid = fopen(file,'w');
fprintf(fid, 'NAME, BONE, X, Y, Z, \r\n');
for i = 1:length(ALs)
    writedata = {temp{1,1}{i,1}, temp{1,2}{i,1}, temp{1,3}(i,1), ...
        temp{1,4}(i,1), temp{1,5}(i,1)};
    fprintf (fid, formatspec, writedata{:});
end
fclose(fid);