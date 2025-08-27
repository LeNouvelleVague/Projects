function coef = spline_c2(x, y)
    % n = length(x) - 1;
    % A = zeros(4*n, 4*n);
    % b = zeros(4*n, 1);
    % nr_ec = 1;

    % for i = 1:n
    %     k = 4*(i-1) + 1;
    %     A(nr_ec, k) = 1;
    %     b(nr_ec) = y(i);
    %     nr_ec += 1;
    % end

    % i = n;
    % h = x(i+1) - x(i);
    % k = 4*(i-1) + 1;
    % A(nr_ec, k) = 1;
    % A(nr_ec, k+1) = h;
    % A(nr_ec, k+2) = h^2;
    % A(nr_ec, k+3) = h^3;
    % b(nr_ec) = y(i+1);
    % nr_ec += 1;

    % for i = 1:n-1
    %     h = x(i+1) - x(i);
    %     k1 = 4*(i-1) + 1;
    %     k2 = 4*i + 1;

    %     A(nr_ec, k1) = 1;
    %     A(nr_ec, k1+1) = h;
    %     A(nr_ec, k1+2) = h^2;
    %     A(nr_ec, k1+3) = h^3;
    %     A(nr_ec, k2) = -1;
    %     nr_ec += 1;

    %     A(nr_ec, k1+1) = 1;
    %     A(nr_ec, k1+2) = 2*h;
    %     A(nr_ec, k1+3) = 3*h^2;
    %     A(nr_ec, k2+1) = -1;
    %     nr_ec += 1;

    %     A(nr_ec, k1+2) = 2;
    %     A(nr_ec, k1+3) = 6*h;
    %     A(nr_ec, k2+2) = -2;
    %     nr_ec += 1;
    % end

    % A(nr_ec, 3) = 2;
    % nr_ec += 1;

    % h = x(n+1) - x(n);
    % k = 4*(n-1) + 1;
    % A(nr_ec, k+2) = 2;
    % A(nr_ec, k+3) = 6*h;

    % coef = A \ b;
end
