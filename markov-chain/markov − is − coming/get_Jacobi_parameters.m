function [G, c] = get_Jacobi_parameters(Link)
    n = size(Link, 1);

    D = diag(diag(eye(n) - Link));
    LU = -(eye(n) - Link - D);
    G = zeros(n-2, n-2);
    for i = 1:n-2
        if D(i,i) ~= 0
            G(i,:) = LU(i,1:n-2) / D(i,i);
        end
    end

    c = zeros(n-2, 1);
    for i = 1:n-2
        if D(i,i) ~= 0
            c(i) = Link(i,n-1) / D(i,i);
        end
    end
end
