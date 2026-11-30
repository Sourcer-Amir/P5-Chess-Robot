function m = rellenar_huecos(m)
% Rellena los huecos de una mascara (fondo 4-conexo que no toca el borde), como dibujar
% rellenos los contornos hijos de cv2.findContours(RETR_CCOMP).
[L, n] = bwlabel(~m, 4);
borde = false(n + 1, 1);
borde(L(1, :) + 1) = true; borde(L(end, :) + 1) = true;
borde(L(:, 1) + 1) = true; borde(L(:, end) + 1) = true;
hueco = ~borde(L + 1);
m = m | (hueco & L > 0);
end
