function trialjft = loadjft(Filejft)

% Filejft='C:\Documents and Settings\pannetier\Mes documents\These\DHErgo\WP2\LowerLimb\Results\RamsisLeftLeg_Clutch_PedalINR1005_01_SD_BMW1_MOTION1.jft';
% test existence
if( ~( exist(Filejft,'file')==2 ) ),
    disp(['pb de lecture non-existent : ',Filejft]);
    return,
end,

%test format
fidJft=fopen(Filejft);
if ( fidJft<=0 | feof(fidJft) ),    disp(['pb de formattage : ',Filejft]);    return,  end,
fclose(fidJft);

%lecture fichier
fid = fopen(Filejft, 'r');
str=textscan(fid,'%s','delimiter','\n');
fclose(fid);
str=str{1};
headers=find(strncmpi('index_',str,6));
freqData=headers(2)-headers(1)-1;
nbJt=(freqData-1)/6;
TimeDb=headers(2)+1;
for iJt=1:nbJt
    trialjft(iJt,1).Time=str2num([char(str(TimeDb:freqData:end))]);
    indDb=headers(2)+2+6*(iJt-1);
    indName=headers(1)+2+6*(iJt-1);
    trialjft(iJt,1).JointName=[str{indName}(1:strfind(str{headers(1)+2},'_')-1)];
    trialjft(iJt,1).Forces = [str2num(char(str(indDb:freqData:end))), ...
        str2num(char(str(indDb+1:freqData:end))), ...
        str2num(char(str(indDb+2:freqData:end)))];
    trialjft(iJt,1).Moments = [str2num(char(str(indDb+3:freqData:end))), ...
        str2num(char(str(indDb+4:freqData:end))), ...
        str2num(char(str(indDb+5:freqData:end)))];
end