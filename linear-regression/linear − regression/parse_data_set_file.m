function [Y, InitialMatrix] = parse_data_set_file(file_path)
  cell InitialMatrix
  fid = fopen(file_path, 'r');
  dims = fscanf(fid, '%d', 2);
  m = dims(1);
  n = dims(2);
  InitialMatrix = zeros(m,n);
  InitialMatrix = fscanf(fid, '%f', [m, n]);
  for i = 1:m
    Y = InitialMatrix{i, 1};
  end
  fclose(fid);
