function y_interp = P_spline(coef, x, x_interp)
    n = length(x) - 1;
    x_interp = x_interp(:);
    m = length(x_interp);
    y_interp = zeros(m, 1);

    for j = 1:m
        xi = x_interp(j);
        interval = -1;
        for i = 1:n
            if xi >= x(i) && xi <= x(i+1)
                interval = i;
                break;
            end
        end

        k = 4*(interval-1) + 1;
        a = coef(k);
        b = coef(k+1);
        c = coef(k+2);
        d = coef(k+3);

        dx = xi - x(interval);
        y_interp(j) = a + b*dx + c*dx^2 + d*dx^3;
    end
end
