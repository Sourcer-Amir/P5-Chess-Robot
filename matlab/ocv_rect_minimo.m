function [w, h] = ocv_rect_minimo(P, idx)
% Lados (w, h) del rectangulo de area minima, como cv2.minAreaRect(P)[1].
% El rectangulo minimo siempre tiene un lado sobre una arista de la envolvente
% (rotating calipers, imgproc/src/rotcalipers.cpp): se prueba cada arista.
% idx: vertices de la envolvente (ocv_envolvente(P)); rasgos_forma ya los tiene.
Q = P(idx, :);
n = size(Q, 1);
if n == 1, w = 0; h = 0; return; end
mejor = inf; w = 0; h = 0;
for i = 1:n
    e = Q(mod(i, n) + 1, :) - Q(i, :);
    L = norm(e);
    if L == 0, continue; end
    u = e / L; v = [-u(2), u(1)];
    a = Q * u'; b = Q * v';
    ww = max(a) - min(a); hh = max(b) - min(b);
    if ww * hh < mejor, mejor = ww * hh; w = ww; h = hh; end
end
end
