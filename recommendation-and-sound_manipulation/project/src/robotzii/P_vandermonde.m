function y_interp = P_vandermonde(coef, x_interp)
    n = length(coef) - 1;
    m = length(x_interp);
    y_interp = zeros(m, 1);

    for i = 1:m
        s = 0;
        for j = 1:n+1
            %s = s + coef(j-1) * x_interp(i)^(j);
            s = s + coef(j) * x_interp(i)^(j-1);
        end
        y_interp(i) = s;
    end
end
