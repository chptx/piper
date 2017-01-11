function writeStl(fv,stlfile);

% Vincent Beauvivre, Renault
% Adrien Chameroy, Altran pour Renault,
% Fonction de transformation d'un volume enveloppe en XML en un fichier STL lisible
% depuis Catia V5

fid=fopen(stlfile,'w');
% disp 'Préparation du fichier stl';

%chaine définissaant une fin de ligne
cariage_return = sprintf('\n'); % char(13);

%nombre de formes (triangles) et de points par forme
faces = fv.faces;
verts = fv.vertices;
nsize = size(faces);
nb_triangles = nsize(1);
nb_points = nsize(2);

wait=waitbar(0,'Exporting STL File','Name','RPxSoft: Saving File');

%init de la chaine à écrire dans le fichier stl
chaine = ['solid INRETS STL' cariage_return];

%boucle pour chaque forme (triangle) dans la strucuture provenant du xml
for i_triangle = 1:nb_triangles;
    try,
        waitbar(i_triangle/nb_triangles,wait);
    end,
    % ecriture du vecteur normal définissant la forme
    Pt1=verts(faces(i_triangle,1),:)';
    Pt2=verts(faces(i_triangle,2),:)';
    Pt3=verts(faces(i_triangle,3),:)';
    
    % on crée la base locale u,v,w
    u=Pt2-Pt1; v=Pt3-Pt1;
    w=[u(2)*v(3)-u(3)*v(2) ; u(3)*v(1)-u(1)*v(3) ; u(1)*v(2)-u(2)*v(1)];
    % w=cross(u,v);
    if norm(w)<1e-5,
      continue,
    end,
    w=-w/norm(w);
%     w=w/norm(w);
    chaine = [chaine '  facet normal ' sci_format(w(1)) ' ' sci_format(w(2)) ' ' sci_format(w(3)) cariage_return];

    
    % ecriture des points définissant la forme
    chaine = [chaine '    outer loop' cariage_return];
    %boucle pour chaque points
    for i_points = 1:nb_points;
        chaine = [chaine '      vertex  '];
        chaine = [chaine sci_format(verts(faces(i_triangle,i_points),1)) ' '];
        chaine = [chaine sci_format(verts(faces(i_triangle,i_points),2)) ' '];
        chaine = [chaine sci_format(verts(faces(i_triangle,i_points),3)) cariage_return];
    end
    chaine = [chaine '    endloop' cariage_return '  endfacet' cariage_return];
    fprintf(fid,chaine); chaine='';
end

%finalisation de la chaine
chaine = [chaine 'endsolid INRETS STL'];

fprintf(fid,chaine);

fclose(fid);
try delete(wait); end,
return,
