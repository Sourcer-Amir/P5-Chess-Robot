function [n, datos, cont_xy, cont_ini, cont_n] = analizar_piezas(plano, u, azul_dif)
% Igual que vision.analizar_formas_tablero: mascara naranja, relleno de huecos, quita manchas
% de area < 200, apertura 5x5 y, por cada figura naranja, sus rasgos, su forma y su casilla.
% plano: imagen rectificada RGB uint8. u: umbrales.
% n: piezas encontradas (maximo MAXP). datos (MAXP x 13), una fila por pieza:
%   [fila col forma cx cy area vertices agudas circ relleno solidez entrantes color]
%   fila y col desde 0 (como en Python); forma: 1 cruz 2 triangulo 3 cuadrado 4 circulo
%   5 pentagono 6 y; color (nombre_color): 4 rojo 5 naranja 6 amarillo 9 azul.
% Contornos (para dibujar): pieza k = cont_xy(cont_ini(k) : cont_ini(k)+cont_n(k)-1, :).
MAXP = 32;
[h, w, ~] = size(plano);
ch = floor(h / 8); cw = floor(w / 8);
mask = hsv_mascara(plano, [0 100 60; 172 100 60], [35 255 255; 180 255 255]);
% Azul aparte: puntaje B - max(R, G) (casillas negras 27-38, blancas 0-29, piezas 100-158).
% azul_dif > 0: umbral fijo. azul_dif = 0: se ajusta a la luz (igual que vision.umbral_azul):
% t = valor que alcanza el 0.2 % mas azul, umbral = floor(0.6 t) entre 60 y 130. Un umbral fijo
% unia dos peones azules a 4 mm (el difuminado entre ellos da 65-87) o perdia piezas con poca luz.
% Antes de juntarla se quitan las manchas de mas de 2 casillas (casillas negras azuladas que se
% tocan por las esquinas harian que el relleno de huecos se tragara tambien a las naranjas).
pa = int16(plano(:, :, 3)) - max(int16(plano(:, :, 1)), int16(plano(:, :, 2)));
if azul_dif > 0
    ua = azul_dif;
else
    cnt_a = accumarray(double(pa(:)) + 256, 1, [511, 1]);
    acum = cumsum(cnt_a(end:-1:1));
    ia = find(acum >= ceil(0.002 * numel(pa)), 1);
    t_a = 255 - (ia(1) - 1);
    ua = min(130, max(60, floor(t_a * 6 / 10)));
end
azul = pa >= ua;
[La, na] = bwlabel(azul, 8);
if na > 0
    cnt = accumarray(double(La(La > 0)), 1, [na, 1]);
    grande = [false; cnt > 2 * ch * cw];
    azul(grande(La + 1)) = false;
end
mask = mask | azul;
mask = rellenar_huecos(mask);
[L, nf, xs, ys, ~, mp] = contornos_figuras(mask);
borrar = false(nf + 1, 1);
for k = 1:nf
    P = trazar_contorno(mp, xs(k) + 1, ys(k) + 1, false, true);
    if ocv_area(P) < 200, borrar(k + 1) = true; end
end
mask(borrar(L + 1)) = false;
elipse = logical([0 0 1 0 0; 1 1 1 1 1; 1 1 1 1 1; 1 1 1 1 1; 0 0 1 0 0]);  % MORPH_ELLIPSE 5x5
mask = morf(morf(mask, elipse, true), elipse, false);
mask = separar_pegadas(mask, ch, cw);

[L, nf, xs, ys, ~, mp] = contornos_figuras(mask);
n = 0; datos = zeros(MAXP, 13);
coder.varsize('cont_xy', [Inf, 2], [1, 0]);
cont_xy = zeros(0, 2); cont_ini = zeros(MAXP, 1); cont_n = zeros(MAXP, 1);
for k = 1:nf
    if n >= MAXP, break; end
    P = trazar_contorno(mp, xs(k) + 1, ys(k) + 1, false, false);
    area = ocv_area(P); per = ocv_perimetro(P);
    if area == 0 || per == 0, continue; end
    % Una pieza mide hasta ~6400 px2 (peones de 23 mm) y una casilla ~10000: una mancha mas grande que 0.8 casillas
    % no es pieza (p. ej. casillas negras que con la luz cambiante salen azuladas).
    if area > 0.8 * ch * cw, continue; end
    [yy, xx] = find(L == k);                              % recorte de la figura
    y1 = min(yy); y2 = max(yy); x1 = min(xx); x2 = max(xx);
    dentro = rellenar_huecos(L(y1:y2, x1:x2) == k);       % como drawContours relleno
    med = zeros(1, 3);
    for c = 1:3
        canal = plano(y1:y2, x1:x2, c);
        med(c) = floor(median(double(canal(dentro))));    % np.uint8 trunca la mediana
    end
    color = nombre_color(med);
    if ~(color >= 4 && color <= 6) && color ~= 9, continue; end   % rojo, naranja, amarillo o azul
    r = rasgos_forma(P, u);
    forma = clasificar_forma(r, u);
    [cx, cy] = ocv_centroide(P);
    if isnan(cx), continue; end
    [~, agudas] = contar_esquinas(P);
    n = n + 1;
    datos(n, :) = [min(max(floor(fix(cy) / ch), 0), 7), min(max(floor(fix(cx) / cw), 0), 7), ...
                   forma, cx, cy, r.area, r.vertices, agudas, r.circ, r.relleno, r.solidez, r.entrantes, color];
    cont_ini(n) = size(cont_xy, 1) + 1; cont_n(n) = size(P, 1);
    cont_xy = [cont_xy; P]; %#ok<AGROW>
end
end
