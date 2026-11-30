function r = rasgos_forma(P, u)
% Medidas de forma de un contorno (igual que vision.rasgos_forma en Python).
%   relleno   = area / rectangulo minimo      solidez = area / envolvente convexa
%   circ      = 4*pi*area / perimetro^2       vertices = lados de approxPolyDP (eps_vertices)
%   entrantes = defectos de convexidad mas profundos que profundidad_entrante * lado mayor
area = ocv_area(P);
per = ocv_perimetro(P);
idx = ocv_envolvente(P);             % una sola vez: la usan el rectangulo y la solidez
[w, h] = ocv_rect_minimo(P, idx);
hull = ocv_area(P(idx, :));
prof = ocv_defectos(P, idx);
r.area = area;
r.relleno = 0; if w * h > 0, r.relleno = area / (w * h); end
r.solidez = 0; if hull > 0, r.solidez = area / hull; end
r.circ = 0; r.vertices = 0;
if per > 0
    r.circ = 4 * pi * area / per ^ 2;
    r.vertices = size(ocv_aprox_poligono(P, u.eps_vertices * per), 1);
end
r.entrantes = sum(prof > u.profundidad_entrante * max(w, h));
end
