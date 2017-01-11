function [FARO,pt]=ReadFaroCsv(nf,delimiter,header);

%% function reading the csv files from the FARO arm
%%pt gives the positions of the spheres and points only

if nargin<3;
    header=12;
end

if nargin<2;
    delimiter=';';
end



C = textread(nf,'%s','delimiter','\n');


ip=0;
for il=header:length(C);

    line=C{il};
    if delimiter==';';vir=findstr(line,',');line(vir)='.';end;
    id=0; for ic=1:length(line);  if strcmpi(line(ic),';');   id=id+1;idel(id)=ic;     end;  end
    type=line(idel(end)+1:end);

    switch  lower(type)
        case {'point', 'compnt'};
            ip=ip+1;
            FARO(ip).name=line(3:idel(1)-1);
            FARO(ip).type=type;
            FARO(ip).X=str2num(line(idel(1)+1:idel(2)-1));
            FARO(ip).Y=str2num(line(idel(2)+1:idel(3)-1));
            FARO(ip).Z=str2num(line(idel(3)+1:idel(4)-1));
            pt(ip,:)=[FARO(ip).X, FARO(ip).Y FARO(ip).Z];

        case 'plane';
            ip=ip+1;
            FARO(ip).name=line(3:idel(1)-1);
            FARO(ip).type=type;
            FARO(ip).X=str2num(line(idel(1)+1:idel(2)-1));
            FARO(ip).Y=str2num(line(idel(2)+1:idel(3)-1));
            FARO(ip).Z=str2num(line(idel(3)+1:idel(4)-1));

        case 'line';
            ip=ip+1;
            FARO(ip).name=line(3:idel(1)-1);
            FARO(ip).type=type;
            FARO(ip).X=[str2num(line(idel(1)+1:idel(2)-1)) str2num(line(idel(7)+1:idel(8)-1))];
            FARO(ip).Y=[str2num(line(idel(2)+1:idel(3)-1)) str2num(line(idel(8)+1:idel(9)-1))];
            FARO(ip).Z=[str2num(line(idel(3)+1:idel(4)-1)) str2num(line(idel(9)+1:idel(10)-1))];


        case 'sphere';
            ip=ip+1;
            FARO(ip).name=line(3:idel(1)-1);
            FARO(ip).type=type;
            FARO(ip).X=str2num(line(idel(1)+1:idel(2)-1));
            FARO(ip).Y=str2num(line(idel(2)+1:idel(3)-1));
            FARO(ip).Z=str2num(line(idel(3)+1:idel(4)-1));
            FARO(ip).diametre=str2num(line(idel(42)+1:idel(43)-1));
            pt(ip,:)=[FARO(ip).X, FARO(ip).Y FARO(ip).Z];

    end


    clear idel line ;
end