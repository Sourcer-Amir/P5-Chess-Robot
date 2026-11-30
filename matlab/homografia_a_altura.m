function Mh = homografia_a_altura(R, t, K, lado_mm, altura_mm, lado_px)
% Homografia imagen -> plano rectificado del plano que esta a altura_mm sobre el tablero.
H = K * [R(:, 1), R(:, 2), R(:, 3) * (-altura_mm) + t(:)];
s = (lado_px - 1) / lado_mm;
Mh = diag([s, s, 1]) / H;
end
