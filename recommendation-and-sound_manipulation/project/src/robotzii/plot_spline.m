function plot_vandermonde(x, y, nr_points)
    coef = spline_c2(x, y);
    xlin = linspace(min(x), max(x), nr_points)';
    ylin = P_spline(coef, x, xlin);

    h = plot(xlin, ylin, '-', x, y, 'o', 'markersize', 5, 'markerfacecolor', 'red', 'color', 'red');
    xlabel('x');
    ylabel('y');
    title('Traiectorie robot - Spline');
    set(gcf, 'color', [0.8 0.8 0.8]);
    grid on;
    grid minor;
endfunction
