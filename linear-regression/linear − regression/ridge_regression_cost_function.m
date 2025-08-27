function [Error] = ridge_regression_cost_function(Theta, Y, FeMatrix, lambda)

  pr = FeMatrix * Theta;

  d = pr - Y;

  m = length(Y);
  mse_part = (1/(2*m)) * sum(d.^2);
  l2_regularization = (lambda/2) * sum(Theta.^2);

  Error = mse_part + l2_regularization;
end
