function [FeatureMatrix] = prepare_for_regression(InitialMatrix)
  for i = 1:m
    for j = 1:n
      if (strcmp(InitialMatrix(i,j), "yes"))
        FeatureMatrix(i,j) = 1;
      elseif (strcmp(InitialMatrix(i,j), "no"))
        FeatureMatrix(i,j) = 1;
      elseif (strcmp(InitialMatrix(i,j), "furnished"))
        FeatureMatrix(i,j) = 0;
        FeatureMatrix(i,j + 1) = 0;
      endif
      elseif (strcmp(InitialMatrix(i,j), "unfurnished"))
        FeatureMatrix(i,j) = 0;
        FeatureMatrix(i,j + 1) = 1;
      endif
      elseif (strcmp(InitialMatrix(i,j), "semi-furnished"))
        FeatureMatrix(i,j) = 1;
        FeatureMatrix(i,j + 1) = 0;
      endif
    else
      FeatureMatrix(i, j) = InitialMatrix(i, j);
    endfor
  endfor

