function [Theta] = gradient_descent(FeatureMatrix, Y, n, m, alpha, iter)
    x_0 = zeros(m, 1);
    b = FeatureMatrix' * Y;
    A = FeatureMatrix' * FeatureMatrix;

    r = b - A * x_0;
    v = r;
    Theta = x_0;
    tol_squared = tol^2;
    k = 1;

    while k <= max_iter && (r' * r) > tol_squared
        t_k = (r' * r) / (v' * A * v);

        Theta = Theta + t_k * v;
        r_new = r - t_k * A * v;

        s_k = (r_new' * r_new) / (r' * r);

        v = r_new + s_k * v;

        r = r_new;
        k = k + 1;
    end

end
