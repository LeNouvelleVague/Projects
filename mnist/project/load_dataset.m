function [X, y] = load_dataset(path)
    date= load(path);

    X = data.X;
    y = data.y;
end
