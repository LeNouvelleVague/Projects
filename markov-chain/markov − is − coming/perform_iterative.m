function [x, err, steps] = perform_iterative(G, c, x0, tol, max_steps)
    x = x0;
    steps = 0;
    err = tol + 1;

    while err > tol && steps < max_steps
        x_new = G * x + c;

        if norm(x) > 0
            err = norm(x_new - x) / norm(x);
        else
            err = norm(x_new - x);
        end
         x = x_new;
        steps = steps + 1;
    end
end

