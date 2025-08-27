function [Adj] = get_adjacency_matrix(Labyrinth)
  m = rows(Labyrinth);
  n = columns(Labyrinth);
  Adj = zeros(m * n + 2, m * n + 2);
  for i = 1:m
    for j = 1:n
      if j > 1 && rem(Labyrinth(i,j), 2) == 0
       Adj((n*(i-1)) + j, (n*(i-1)) + j - 1) = 1;
       Adj((n*(i-1)) + j - 1, (n*(i-1)) + j) = 1;
      endif
      if i > 1 && Labyrinth(i,j) < 8
        Adj((n*(i-1)) + j, (n*(i-2)) + j) = 1;
        Adj((n*(i-2)) + j, (n*(i-1)) + j) = 1;
      endif
      if j == 1 && rem(Labyrinth(i,j), 2) == 0
       Adj(n*(i-1) + j, n*m + 2) = 1;
      endif
      if i == 1 && Labyrinth(i,j) < 8
       Adj((n*(i-1)) + j, n*m + 1) = 1;
      endif
      if i == m && rem(Labyrinth(i,j), 8) < 4
       Adj((n*(i-1)) + j, n*m + 1) = 1;
      endif
      if j == n && rem(Labyrinth(i,j), 4) < 2
       Adj((n*(i-1)) + j, n*m + 2) = 1;
      endif
    endfor
  endfor
  Adj(m*n+1, m*n+1) = 1;
  Adj(m*n+2, m*n+2) = 1;
  %starile de WIN/LOSE
disp(Adj);
