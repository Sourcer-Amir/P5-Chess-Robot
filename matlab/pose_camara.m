function [R, t, ok] = pose_camara(esq, lado_mm, K)
% Pose de la camara con las 4 esquinas del marco (como cv2.solvePnP con SOLVEPNP_IPPE).
% esq: 4x2 en px (sup-izq, sup-der, inf-der, inf-izq). Devuelve R (3x3) y t (3x1) del
% marco del tablero a la camara; ok = false si fallo (como cuando solvePnP falla).
% Se parte de la homografia y se afina con Gauss-Newton
% minimizando el error de reproyeccion.
obj = [0, 0; lado_mm, 0; lado_mm, lado_mm; 0, lado_mm];
xn = (K \ [esq, ones(4, 1)]')';
xn = xn(:, 1:2) ./ xn(:, 3);
Hn = ocv_transformacion_perspectiva(obj, xn);
lam = 2 / (norm(Hn(:, 1)) + norm(Hn(:, 2)));
if Hn(3, 3) * lam < 0, lam = -lam; end
r1 = Hn(:, 1) * lam; r2 = Hn(:, 2) * lam;
[U, ~, V] = svd([r1, r2, cross(r1, r2)]);
R = U * diag([1, 1, det(U * V')]) * V';
t = Hn(:, 3) * lam;
X = [obj, zeros(4, 1)]';
for it = 1:20
    [e, J] = residuo(R, t, X, xn);
    d = -(J' * J + 1e-12 * eye(6)) \ (J' * e);
    if any(~isfinite(d)), break; end
    R = R * rodrigues(d(1:3)); t = t + d(4:6);
    if norm(d) < 1e-12, break; end
end
ok = all(isfinite(R(:))) && all(isfinite(t)) && t(3) > 0;
end

function [e, J] = residuo(R, t, X, xn)
e = proy(R, t, X, xn); J = zeros(numel(e), 6); h = 1e-7;
for k = 1:6
    d = zeros(6, 1); d(k) = h;
    J(:, k) = (proy(R * rodrigues(d(1:3)), t + d(4:6), X, xn) - e) / h;
end
end

function e = proy(R, t, X, xn)
Y = R * X + t;
p = (Y(1:2, :) ./ Y(3, :))';
e = reshape(p - xn, [], 1);
end

function Rm = rodrigues(w)
th = norm(w);
if th < 1e-15, Rm = eye(3); return; end
k = w / th; Kx = [0, -k(3), k(2); k(3), 0, -k(1); -k(2), k(1), 0];
Rm = eye(3) + sin(th) * Kx + (1 - cos(th)) * (Kx * Kx);
end
