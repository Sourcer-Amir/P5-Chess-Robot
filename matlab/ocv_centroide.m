function [cx, cy, a] = ocv_centroide(P)
% Centroide con cv2.moments del contorno (momentos del poligono, no de los pixeles).
x = P(:, 1); y = P(:, 2); xn = x([2:end, 1]); yn = y([2:end, 1]);
c = x .* yn - xn .* y;
a = sum(c) / 2;
if a == 0, cx = NaN; cy = NaN; return; end
cx = sum((x + xn) .* c) / (6 * a);
cy = sum((y + yn) .* c) / (6 * a);
end
