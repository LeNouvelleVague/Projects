function [J, grad] = cost_function(params, X, y, lambda, input_layer_size, hidden_layer_size, output_layer_size)

    m = size(X, 1);

    Theta1 = reshape(params(1:hidden_layer_size * (input_layer_size + 1)), ...
                      hidden_layer_size, (input_layer_size + 1));

    Theta2 = reshape(params((1 + (hidden_layer_size * (input_layer_size + 1))):end), ...
                      output_layer_size, (hidden_layer_size + 1));
   Theta1_grad = zeros(size(Theta1));
    Theta2_grad = zeros(size(Theta2));

    a1 = [ones(m, 1) X];

    z2 = a1 * Theta1';
    a2 = sigmoid(z2);
    a2 = [ones(m, 1) a2];
   z3 = a2 * Theta2';
    a3 = sigmoid(z3);

    y_matrix = zeros(m, output_layer_size);
    for i = 1:m
        y_matrix(i, y(i)) = 1;
    end
    re = (lambda/(2*m)) * (sum(sum(Theta1(:, 2:end).^2)) + sum(sum(Theta2(:, 2:end).^2)));
    J = (-1/m) * sum(sum(y_matrix .* log(a3) + (1 - y_matrix) .* log(1 - a3))) + re;

    for i = 1:m
        a1i = a1(i, :)';
        a2i = a2(i, :)';
        a3i = a3(i, :)';

        yi = zeros(output_layer_size, 1);
        yi(y(i)) = 1;

        delta3 = a3i - yi;

        delta2 = (Theta2' * delta3) .* [1; sigmoidGradient(z2(i, :)')];
        delta2 = delta2(2:end);

        Theta2_grad = Theta2_grad + delta3 * a2i';
        Theta1_grad = Theta1_grad + delta2 * a1i';
    end

    Theta1_grad = (1/m) * Theta1_grad;
    Theta2_grad = (1/m) * Theta2_grad;

    Theta1_grad(:, 2:end) = Theta1_grad(:, 2:end) + (lambda/m) * Theta1(:, 2:end);
    Theta2_grad(:, 2:end) = Theta2_grad(:, 2:end) + (lambda/m) * Theta2(:, 2:end);

    grad = [Theta1_grad(:); Theta2_grad(:)];
end
