function [decoded_path] = decode_path(path, lines, cols)
    path_length = length(path);

    decoded_path = zeros(path_length, 2);

    for i = 1:path_length
        if path(i) <= lines * cols
            row = floor((path(i) - 1) / cols) + 1;
            col = mod(path(i) - 1, cols) + 1;

            decoded_path(i, :) = [row, col];
        else
            decoded_path(i, :) = [0, 0];
        end
    end
end
