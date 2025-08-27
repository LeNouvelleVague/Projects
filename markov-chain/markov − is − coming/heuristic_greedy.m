function [path] = heuristic_greedy(start_position, probabilities, Adj)
    n = length(probabilities);
    WIN = n - 1;

    path = start_position;
    current = start_position;

    while current != WIN
        adjacent_states = find(Adj(current, :) > 0);

        if isempty(adjacent_states)
            return;
        end

        [~, idx] = max(probabilities(adjacent_states));
        next_state = adjacent_states(idx);
        path = [path; next_state];
        current = next_state;

        if length(path) > n
            break;
        end
    end
end
