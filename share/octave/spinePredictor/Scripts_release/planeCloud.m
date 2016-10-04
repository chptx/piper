function [centre,normal,d2]=planeCloud(p)
%
% Fits a plane through a cloud of points, with a least sum of square  
%     of distances between the points and the plane.
%
% [centre,normal,d2]=planeCloud(p)
%
% input: p, coordinates of points, 
%              p(i,1), x coordinate of point i
%              p(i,2), y coordinate of point i
%              p(i,3), z coordinate of point i.
% output: centre, one of the points of the plane (chosen as the centre 
%                    of gravity of the points).
%         normal, normal to the plane.
%         d2, sum of squares of distances.
%
% C.Lecomte, Summer 2015.
%
centre=mean(p,1);
%
s=p-repmat(centre,size(p,1),1);
%
M=s.'*s;
[N,D]=eig(M);
%
d2=D(1,1);
normal=N(:,1);
%
%
%