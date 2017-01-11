function faro = LireTxtFaro(fname, entete)

%--------------------------------------------------------------------------
%Cette fonction permet de lire un fichier txt créé à partir de mesures
%FARO;
%
%Historique des révisions majeures:
%Rev 1.0 17/10/2011: J. BULLE Création de la fonction
%
%Entrée:
% - fname  : nom du fichier .txt à lire
% - entete : nombre de lignes qui composent l'entête du fichier .txt
%
%Sortie:
% - faro : structure contenant le nom des points et leurs coordonnées
%
%REMARQUE: les virgules dans le fichier txt doivent être remplacées par des
%points!!!
%--------------------------------------------------------------------------

fid=fopen(fname, 'rt');  %rt : pour ouvrir en mode texte
ipt=0;

%saut de l'entête du fichier
if entete~=0
    for ilin=1:entete
        line=fgetl(fid);
    end
end

while feof(fid)==0
    if length(line)>9
        if line(1:9)=='ETIQUETTE'
            ipt=ipt+1;
            faro(ipt).name=line(15:length(line));
            line=fgetl(fid);
            line=fgetl(fid);
            line=fgetl(fid);
            if length(line)>0
                if line(1)=='X'
                    faro(ipt).x=str2num(line(5:14));
                    line=fgetl(fid);
                    faro(ipt).y=str2num(line(5:14));
                    line=fgetl(fid);
                    faro(ipt).z=str2num(line(5:14));
%                     plot3(faro(ipt).x, faro(ipt).y, faro(ipt).z,'o','MarkerEdgeColor','k', 'MarkerFaceColor', 'g', 'MarkerSize', 2);
%                     hold on;
%                     axis equal;
                else
                    ipt=ipt-1;
                end
            else
                ipt=ipt-1;
            end
        else line=fgetl(fid);
        end
    else line=fgetl(fid);
    end
end

fclose(fid);