function plot_vandermonde(x, y, nr_points)
    coef = vandermonde(x, y);
    xlin = linspace(min(x), max(x), nr_points)';
    ylin = P_vandermonde(coef, xlin);

    h = plot(xlin, ylin, '-', x, y, 'o', "markersize", 5, 'markerfacecolor', 'red', "color", "red");
    xlabel('x');
    ylabel('y');
    title('Traiectorie robot - Vandermonde');
    set(gcf, 'color', [0.8 0.8 0.8]); %gri
    grid on;
    grid minor;
endfunction
