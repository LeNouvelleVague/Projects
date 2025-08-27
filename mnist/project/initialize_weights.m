function [matrix] = initialize_weights(L_prev, L_next)

    e = sqrt(6) / sqrt(L_ant + L_post);

    matrix = rand(L_post, L_ant) * 2 * e - e;
end
