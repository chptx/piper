function SaveData(Mrk,file,type) %SaveData(Mrk,Cpt,file,type)

% Fonction de sauvegarde
% Cette fonction permet de sauvegarder les données lues et/ou traitées.
% Formats d'écriture : si type == 1, *.csv, sinon *.mat
% Usage : 
% SaveData(Mrk,Cpt,file,type)
% Mrk : données marqueurs
% Cpt : données capteurs
% file : nom de fichier

if type == 1,
% Données marqueurs
    NEWLINE = sprintf('\n');
    str = ['TRAJECTORIES' , NEWLINE ,...
            '100,Hz'];

    nData=1;
    strM=',';
    strXYZ='Field #';
    for i=1:length(Mrk),
        strM=[strM Mrk(i).Name ',' ',' ','];
        strXYZ=[strXYZ ',X,Y,Z'];
        nData=nData+3;
    end

    str=[str , NEWLINE , strM , NEWLINE , strXYZ];

    data=repmat([1:length(Mrk(1).Data(:,1))]',1,1);
    iData=2;
    for i=1:length(Mrk),
        data(:,iData:iData+2)= Mrk(i).Data;
        iData=iData+3;
    end
    for ifr=1:size(data,1),
        str=[str , NEWLINE ,sprintf('%0.2f,', data(ifr,:))];
    end,

%     % Données capteurs
%     str2 = ['ANALOG' , NEWLINE ,...
%             '100,Hz'];
% 
%     nData=1;
%     strFM='Sample #';
%     strU='Unit:';
%     for i=1:length(Cpt),
%         strFM=[strFM ',Fx' num2str(i) ',Fy' num2str(i) ',Fz' num2str(i) ...
%             ',Mx' num2str(i) ',My' num2str(i) ',Mz' num2str(i)];
%         strU=[strU ',N,N,N,Nmm,Nmm,Nmm'];
%         nData=nData+6;
%     end
% 
%     str2=[str2 , NEWLINE , strFM , NEWLINE , strU];
% 
%     data2=repmat([1:length(Cpt(1).Forces(:,1))]',1,1);
%     iData2=2;
%     for i=1:length(Cpt),
%         data2(:,iData2:iData2+2)= Cpt(i).Forces;
%         data2(:,iData2+3:iData2+5)= Cpt(i).Moments;
%         iData2=iData2+6;
%     end
%     for ifr=1:size(data2,1),
%         str2=[str2 , NEWLINE ,sprintf('%0.2f,', data2(ifr,:))];
%     end,
% 
    residu = [str];%residu = [str , NEWLINE , str2];

% Ecriture du fichier

    fid = fopen(strcat(file,'.csv'), 'w');
    fprintf(fid,'%s',residu);
    fclose(fid);
else
    clear NEWLINE; clear str; clear strM; clear strXYZ; clear nData;
    clear data; clear iData; clear str2; clear strFM; clear strU;
    clear data2; clear iData2; clear residu; clear i; clear ifr;
    save file;
end


return,


