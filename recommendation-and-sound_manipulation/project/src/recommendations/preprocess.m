function reduced_mat = preprocess(mat, min_reviews)

  nr_rev = sum(mat != 0, 2);

  valid_rows = nr_rev >= min_reviews;
  reduced_mat = mat(valid_rows, :);
end