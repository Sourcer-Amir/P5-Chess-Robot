function [L, n, xs, ys, cuenta, mp] = contornos_figuras(m)
% Etiqueta las figuras (8-conexas) de la mascara y prepara lo necesario para trazar su
% borde externo con trazar_contorno(mp, xs(k)+1, ys(k)+1, false, ...):
% mp = mascara con un pixel de ceros alrededor; (xs, ys) primer pixel de cada figura.
[L, n] = bwlabel(m, 8);
[xs, ys, cuenta] = primer_pixel(L, n);
mp = false(size(m) + 2);
mp(2:end - 1, 2:end - 1) = m;
end
