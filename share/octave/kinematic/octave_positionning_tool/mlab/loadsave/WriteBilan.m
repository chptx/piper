function WriteBilan(nomf,bilan)
%WriteBilan.m Ecrire le bilan de l'etat de lieu dans un fichier 
%
%   WriteBilan(Nomf,Bilan)
%
%   Entree
%   nomf        :  nom de fichier pour sauvegarder le bilan d'inspection
%   Bilan       :  struct('Name',nom,'NbOfMissingImages',100,'MissingImages',50)
%
%   Auteur: Xuguang WANG, INRETS-LBMC
%   Version 1: 18/10/2010
%
%

fid=fopen(nomf,'w');
if(fid<=0), disp(['pb d ecriture du fichier :',nomf]), return, end,

for imarq=1:length(bilan)
    fprintf(fid,'%s :',bilan(imarq).Name);
    kompt=bilan(imarq).NbOfMissingImages;
    if kompt>0
        for imag_m=1:kompt
            if imag_m==1
                fprintf(fid,'%g-',bilan(imarq).MissingImages(imag_m));
            else
                if bilan(imarq).MissingImages(imag_m)-bilan(imarq).MissingImages(imag_m-1)>1
                    fprintf(fid,'%g,',bilan(imarq).MissingImages(imag_m-1));
                    fprintf(fid,'%g-',bilan(imarq).MissingImages(imag_m));
                end
                if imag_m==kompt
                    fprintf(fid,'%g,',bilan(imarq).MissingImages(kompt));
                end
            end
        end
    end
    fprintf(fid,'\n');
end

return,
