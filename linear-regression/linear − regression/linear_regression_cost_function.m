function [Error] = linear_regression_cost_function(Theta, Y, FeatureMatrix)
  function [Error] = linear_regression_cost_function(Theta, Y, FeatureMatrix)
  predictions = FeatureMatrix * Theta;
  differences = predictions - Y;

  m = length(Y);
  Error = (1/(2*m)) * sum(differences.^2);
end
