function [xs, ys, cuenta] = primer_pixel(L, n)
% Para cada etiqueta 1..n de L: su primer pixel en orden de lectura (fila por fila, como
% recorre OpenCV) y cuantos pixeles tiene. xs, ys desde 1.
[H, W] = size(L);
Lt = L';                                % al trasponer, find() recorre fila por fila
idx = find(Lt > 0);
lab = double(Lt(idx));
xx = mod(idx - 1, W) + 1; yy = floor((idx - 1) / W) + 1;
xs = zeros(n, 1); ys = zeros(n, 1);
r = numel(lab):-1:1;                    % al revisar al reves, el primero en orden queda al final
xs(lab(r)) = xx(r); ys(lab(r)) = yy(r);
cuenta = accumarray(lab, 1, [n, 1]);
end
