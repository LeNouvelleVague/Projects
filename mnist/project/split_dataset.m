function [X_train, y_train, X_test, y_test] = split_dataset(X, y, percent)
    m = size(X, 1);

    i = randperm(m);

    split_point = round(m * percent);

    tri = i(1:split_point);
    tsi = i(split_point+1:end);

    X_t = X(tri, :);
    Y_t = y(tri);

    X2 = X(tsi, :);
    y2 = y(tsi);
end
