function FARO=LireFichierFARO(f)

% Lecture du fichier de mesure FARO
% Récupération des coordonnées dans le fichier FARO des entités
% mesurées.
% Auteur : Xuguang Wang
% Modifications : Romain Pannetier - 03/09
%                 Georges Beurier - 04/09
% Usage : 
% FARO=LireFichierFARO('F:\Manip_Renault\Mesure_capteurs_FARO\PF_SIEGE.txt');
% Format données en sortie : 
%	FARO(i).nom : nom de l’entité
%	FARO(i).x : coordonnée x de l’entité (dans le repère du bras FARO)
%	FARO(i).y : coordonnée y de l’entité (dans le repère du bras FARO)
%	FARO(i).z : coordonnée z de l’entité (dans le repère du bras FARO)


C = textread(f,'%s','delimiter','\n');
i=1;
fline=18;
while fline<length(C)
    if strncmp(C{fline},'LABEL: M_',length('LABEL: M_'))
        FARO{i}.nom = C{fline}(10:end);
        if strncmp(C{fline+1},'X',1), %point
            FARO{i}.type='point';
            FARO{i}.x = str2num(C{fline+1}(4:end));
            FARO{i}.y = str2num(C{fline+2}(4:end));
            FARO{i}.z = str2num(C{fline+3}(4:end));
            fline=fline+6;
        elseif strncmp(C{fline+6},'D',1), %sphere
            FARO{i}.type='sphere';
            FARO{i}.x = str2num(C{fline+3}(4:end));
            FARO{i}.y = str2num(C{fline+4}(4:end));
            FARO{i}.z = str2num(C{fline+5}(4:end));
            FARO{i}.d = str2num(C{fline+6}(4:end));
            fline=fline+10;
        elseif strncmp(C{fline+6},'F',1), %plan
            indiplan=findstr(FARO{i}.nom,'I:');
            indjplan=findstr(FARO{i}.nom(indiplan(end):end),'J:');
            if length(indjplan)~=1
                disp(['un probleme pour ''',FARO{i}.nom,''''])
                break
            end
            indkplan=findstr(FARO{i}.nom(indiplan(end):end),'K:');
            if length(indkplan)~=1
                disp(['un probleme pour ''',FARO{i}.nom,''''])
                break
            end
            FARO{i}.type='plan';
            indjplan=indiplan(end)+indjplan-1;
            indkplan=indiplan(end)+indkplan-1;
            FARO{i}.u = str2num(FARO{i}.nom(indiplan(end)+2:indjplan-1));
            FARO{i}.v = str2num(FARO{i}.nom(indjplan+2:indkplan-1));
            FARO{i}.w = str2num(FARO{i}.nom(indkplan+2:end));
            FARO{i}.x = str2num(C{fline+3,1}(4:end));
            FARO{i}.y = str2num(C{fline+4,1}(4:end));
            FARO{i}.z = str2num(C{fline+5,1}(4:end));
            FARO{i}.nom=FARO{i}.nom(1:indiplan(end)-1);
            fline=fline+8;
        else
            disp(['un probleme pour ''',FARO{i}.nom,''''])
        end
        i=i+1;
    end
end