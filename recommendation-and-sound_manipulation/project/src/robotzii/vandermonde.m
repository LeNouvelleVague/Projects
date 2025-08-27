function coef = vandermonde(x, y)
    n = length(x) - 1; %gr pol
    V = zeros(n+1, n+1); %M vander
    for i = 1:n+1
        for j = 1:n+1
            V(i, j) = x(i)^(j-1);
        end
    end
    coef = V \ y;
end