function [Error] = lasso_regression_cost_function(Theta, Y, FeMatrix, lambda)

  pr = FeMatrix * Theta;

  d = pr - Y;

  m = length(Y);
  mse_part = (1/(2*m)) * sum(d.^2);
  l1_r = lambda * sum(abs(Theta));

  Error = mse_part + l1_r;
end
