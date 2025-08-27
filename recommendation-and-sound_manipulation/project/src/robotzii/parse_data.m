function [x, y] = parse_data(filename)
    fid = fopen(filename, 'r');
    
    n = fscanf(fid, '%d', 1);
    x = fscanf(fid, '%f', n+1);
    x = x(:);
    y = fscanf(fid, '%f', n+1); y = y(:);

    fclose(fid);
end
