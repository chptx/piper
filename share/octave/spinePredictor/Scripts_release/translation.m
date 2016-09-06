function Xt = translation(X,vect)
% Translates the list of points X=[x,y,z] by the vector vect.

    N = size(X); % Dimension of the list of points given.
    
    Xt =  zeros(N);
    for i=1:N(1)
        Xt(i,:) = X(i,:) + vect;
    end
    
end