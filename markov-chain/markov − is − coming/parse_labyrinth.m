function [Labyrinth] = parse_labyrinth(file_path)

  fid = fopen(file_path, 'r');
  dims = fscanf(fid, '%d', 2);
  m = dims(1);
  n = dims(2);
  M = fscanf(fid, '%f', [m, n]);
  M = transpose(M);
  Labyrinth = zeros(m, n);
  for i = 1:m
    for j = 1:n
      Labyrinth(i, j) = bin2dec(mat2str(M(i,j)));
    end
  end
  fclose(fid);
