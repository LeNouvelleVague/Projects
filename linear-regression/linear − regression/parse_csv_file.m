function [Y, InitialMatrix] = parse_csv_file(file_path)
  fid = fopen('filename.csv', 'r');
  InitialMatrix = textscan(fid, '%d,%d,%d,%d,%d,%s,%s,%s,%s,%s,%d,%s,%s', 'Delimiter', ',', 'HeaderLines', 1);
  [m, n] = size(InitialMatrix);
  Y = InitialMatrix(:,1);
  fclose(fid);
