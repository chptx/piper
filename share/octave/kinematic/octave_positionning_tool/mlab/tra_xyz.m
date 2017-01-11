function tra_xyz(rep,orig,eche,couleur)
%TRA_XYZ.m tracer 

disp 'value'
x=rep(:,1);
x
y=rep(:,2);
z=rep(:,3);
%plot3(x,y,z,couleur);

a = [85.18 85.18 85.18];
b = [165.66 165.66 165.66];
c = [-935.22 -935.22 -935.22];

%starts = zeros(3,3);
starts = [a' b' c'];
disp 'start'
starts(:,1)
starts(:,2)
starts(:,3)
ends = [x y z];
disp 'end'
ends(:,1)
ends(:,2)
ends(:,3)
quiver3(starts(:,1), starts(:,2), starts(:,3), ends(:,1), ends(:,2), ends(:,3),100)
hold on;
%axis equal

end