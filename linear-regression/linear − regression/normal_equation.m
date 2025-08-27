function [Theta] = normal_equation(FeaturesMatrix, Y, tol, iter)

    [m, n] = size(FeaturesMatrix);

    A = FeaturesMatrix' * FeaturesMatrix;
    b = FeaturesMatrix' * Y;

    if ~(all((2*abs(diag(FeaturesMatrix))) >= sum(abs(FeaturesMatrix),2)) && all(diag(FeaturesMatrix) > 0))
        Theta = zeros(n, 1);
        return;
        end
    endif

    x_0 = zeros(m, 1);

    Theta = gradient_descent(FeatureMatrix, Y, n, m, tol, iter)
end

