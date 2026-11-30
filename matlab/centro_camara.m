function [nadir, altura] = centro_camara(R, t, lado_mm, lado_px)
% Nadir de la camara en px del plano rectificado y su altura sobre el tablero (mm).
C = -R' * t(:);
s = (lado_px - 1) / lado_mm;
nadir = [C(1) * s, C(2) * s];
altura = -C(3);
end
