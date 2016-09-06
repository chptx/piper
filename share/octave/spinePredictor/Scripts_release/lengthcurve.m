function l = lengthcurve(curve)
% Returns the length of the curve (list of points : [x, y, z]).

    l = 0;
    for i=1:size(curve,1)-1
        l = l+norm(curve(i,:)-curve(i+1,:));
    end
end