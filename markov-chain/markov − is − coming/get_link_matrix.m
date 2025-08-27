function [Link] = get_link_matrix(Labyrinth)

  [n, m] = size(Labyrinth);
  states_count = n * m + 2;
  Link = zeros(states_count, states_count);
   WIN = states_count - 1;
  LOSE = states_count;
  for i = 1:n
     for j = 1:m
       current_idx = (i-1) * m + j;

           cell_type = Labyrinth(i, j);

            if cell_type == 0
                % jos
                if i > 1
                    up_idx = (i-2) * m + j;
                    Link(current_idx, up_idx) = 0.25;
                else
                    Link(current_idx, LOSE) = Link(current_idx, LOSE) + 0.25;
                end

                % drepata
                if j < m
                    right_idx = (i-1) * m + j + 1;
                    Link(current_idx, right_idx) = 0.25;
                else
                    Link(current_idx, LOSE) = Link(current_idx, LOSE) + 0.25;
                end

                % sub
                if i < n
                    down_idx = i * m + j;
                    Link(current_idx, down_idx) = 0.25;
                else
                    Link(current_idx, LOSE) = Link(current_idx, LOSE) + 0.25;
                end

                % stanga
                if j > 1
                    left_idx = (i-1) * m + j - 1;
                    Link(current_idx, left_idx) = 0.25;
                else
                    Link(current_idx, LOSE) = Link(current_idx, LOSE) + 0.25;
                end

            elseif cell_type == 1
                Link(current_idx, LOSE) = 1;

            elseif cell_type == 2
                Link(current_idx, LOSE) = 1;

            elseif cell_type == 3
                Link(current_idx, WIN) = 1;
            end
        end
    end

    Link(WIN, WIN) = 1;
    Link(LOSE, LOSE) = 1;
end
