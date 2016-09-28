function Qtransf = sample(Q,x)
% Resample a list of points Q according to the x coordinates.
% CAREFUL : Q and x must have the same length, and x(1) must be the same as
% Q(1,1).
    
    Qtransf = Q;
    j = 1;
    for i=2:size(Q,1)
        a = (Q(i,2)-Q(i-1,2))/(Q(i,1)-Q(i-1,1));
        b = Q(i,2) - (a*Q(i,1));
        while j <= size(x,1) && Q(i,1) >= x(j)
            Qtransf(j,1) = x(j);
            Qtransf(j,2) = a*x(j) + b;
            j = j+1;
        end
    end

end