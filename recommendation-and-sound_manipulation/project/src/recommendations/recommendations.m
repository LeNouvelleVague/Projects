function recoms = recommendations(path, liked_theme, nr_rec, min_reviews, num_features)
  A = read_mat(path);

  nr_them = sum(A != 0, 1);
  mask_valid = nr_them >= min_reviews;
  them_valid = find(mask_valid);

  licked_i = find(them_valid == liked_theme, 1);

  A_filtrat = A(:, mask_valid);
  [n, r] = size(A_filtrat);
  k = min([num_features, n, r]);

  try
    [~, ~, V] = svds(A_filtrat, k);
  catch
    [~, ~, V_full] = svd(A_filtrat, 'econ');
    V = V_full(:, 1:k);
  end

  V_norms = sqrt(sum(V.^2, 2)); % 3
  V_norms(V_norms == 0) = eps;
  V_normal = V ./ V_norms;

  sims = V_normal * V_normal(licked_i, :)';  % 4

  sims(licked_i) = -Inf;


  [~, sorted_idx] = sort(sims, 'descend'); %5
  top_n = min(nr_rec, length(sorted_idx));
  recoms = them_valid(sorted_idx(1:top_n));
end
