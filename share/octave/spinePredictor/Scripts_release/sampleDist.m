function Qtransf = sampleDist(Q,dist)
% Resample a list of points Q with equal distance between each points of
% the curve according to the distance dist.
    
    Qtransf(1,:) = Q(1,:);
    i = 1;
    j = 1;
    n = 2;
    X1 = [0 0 0];
    X2 = [0 0 0];
    while i < size(Q,1)
        dist1 = 0;
        while j < size(Q,1) && dist1 < dist
            j = j+1;
            dist1 = dist1 + norm(Q(j-1,:)-Q(j,:));
        end
        Qtransf(n,:) = Q(j,:);
        n = n+1;
        i = j;
    end

end