function saveStl(fv,stlfile);
% Sauve un patch en stl
% usage saveStl(fv,'monfichier.stl');
% avec fv.faces=matrice(NbFace,3)
%      fv.vertices=matrice(NbSommet,3)
% G.Beurier
Data{1}='solid IFSTTAR STL';
pt1=fv.vertices(fv.faces(:,1),:);
pt2=fv.vertices(fv.faces(:,2),:);
pt3=fv.vertices(fv.faces(:,3),:);
Nor=cross(pt1-pt2,pt3-pt2);
NNor=(Nor(:,1).^2+Nor(:,2).^2+Nor(:,3).^2).^.5;
Norn=Nor./repmat(NNor,1,3);
%élimination des triangles à aire nulle (normale nulle)
IndNul=(NNor~=0);
ValNum=[Norn(IndNul,:) pt1(IndNul,:) pt2(IndNul,:) pt3(IndNul,:)];
Data{2}=sprintf('facet normal %e %e %e\r\n    outer loop\r\n      vertex %e %e %e\r\n      vertex %e %e %e\r\n      vertex %e %e %e\r\n    endloop\r\n  endfacet\r\n',ValNum');
Data{2}=Data{2}(1:end-2);%on retire le dernier \r\n pour faire plus beau
Data{3}='endsolid IFSTTAR STL';

fid=fopen(stlfile,'w');
fprintf(fid,'%s\r\n',Data{:});
fclose(fid);