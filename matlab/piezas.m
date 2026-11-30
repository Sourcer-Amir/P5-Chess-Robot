classdef piezas
% Las piezas en el plano rectificado: mascaras, separar pegadas, rasgos de forma, clasificacion
% y color. Uso: piezas.analizar(plano, umbrales, azul_dif), ...
% (antes: un archivo por funcion; ver p5/matlab de 2026-11-30)
methods (Static)
    function [n, datos, cont_xy, cont_ini, cont_n] = analizar(plano, u, azul_dif)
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
    mask = ocv.en_rango(plano, [0 100 60; 172 100 60], [35 255 255; 180 255 255]);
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
    mask = piezas.rellenar_huecos(mask);
    [L, nf, xs, ys, ~, mp] = ocv.contornos(mask);
    borrar = false(nf + 1, 1);
    for k = 1:nf
        P = ocv.trazar_contorno(mp, xs(k) + 1, ys(k) + 1, false, true);
        if ocv.area(P) < 200, borrar(k + 1) = true; end
    end
    mask(borrar(L + 1)) = false;
    elipse = logical([0 0 1 0 0; 1 1 1 1 1; 1 1 1 1 1; 1 1 1 1 1; 0 0 1 0 0]);  % MORPH_ELLIPSE 5x5
    mask = ocv.morf(ocv.morf(mask, elipse, true), elipse, false);
    mask = piezas.separar_pegadas(mask, ch, cw);

    [L, nf, xs, ys, ~, mp] = ocv.contornos(mask);
    n = 0; datos = zeros(MAXP, 13);
    coder.varsize('cont_xy', [Inf, 2], [1, 0]);
    cont_xy = zeros(0, 2); cont_ini = zeros(MAXP, 1); cont_n = zeros(MAXP, 1);
    for k = 1:nf
        if n >= MAXP, break; end
        P = ocv.trazar_contorno(mp, xs(k) + 1, ys(k) + 1, false, false);
        area = ocv.area(P); per = ocv.perimetro(P);
        if area == 0 || per == 0, continue; end
        % Una pieza mide hasta ~6400 px2 (peones de 23 mm) y una casilla ~10000: una mancha mas grande que 0.8 casillas
        % no es pieza (p. ej. casillas negras que con la luz cambiante salen azuladas).
        if area > 0.8 * ch * cw, continue; end
        [yy, xx] = find(L == k);                              % recorte de la figura
        y1 = min(yy); y2 = max(yy); x1 = min(xx); x2 = max(xx);
        dentro = piezas.rellenar_huecos(L(y1:y2, x1:x2) == k);       % como drawContours relleno
        med = zeros(1, 3);
        for c = 1:3
            canal = plano(y1:y2, x1:x2, c);
            med(c) = floor(median(double(canal(dentro))));    % np.uint8 trunca la mediana
        end
        color = piezas.color(med);
        if ~(color >= 4 && color <= 6) && color ~= 9, continue; end   % rojo, naranja, amarillo o azul
        r = piezas.rasgos(P, u);
        forma = piezas.clasificar(r, u);
        [cx, cy] = ocv.centroide(P);
        if isnan(cx), continue; end
        [~, agudas] = piezas.contar_esquinas(P);
        n = n + 1;
        datos(n, :) = [min(max(floor(fix(cy) / ch), 0), 7), min(max(floor(fix(cx) / cw), 0), 7), ...
                       forma, cx, cy, r.area, r.vertices, agudas, r.circ, r.relleno, r.solidez, r.entrantes, color];
        cont_ini(n) = size(cont_xy, 1) + 1; cont_n(n) = size(P, 1);
        cont_xy = [cont_xy; P]; %#ok<AGROW>
    end
    end

    function mask = separar_pegadas(mask, ch, cw)
    % Igual que vision.separar_pegadas. Dos piezas vecinas que se tocan salen como una sola mancha
    % (p. ej. Rey y Dama azules: se leia una "y"). Ninguna pieza sola pasa de ~85 px y una casilla
    % mide 100, asi que una mancha de mas de 1.15 casillas de ancho (o alto) son dos piezas. Solo esa
    % se corta (2 px) en su parte mas angosta a +-30 px de la linea de casilla que la atraviesa: ahi
    % se tocan. Cortar justo en la linea dejaba pegado al vecino el pedazo que se sale de su casilla.
    % Coordenadas: en Python x0 (0-based); aqui x = x0 + 1.
    [L, nl] = bwlabel(mask, 8);
    if nl == 0, return; end
    x1 = inf(nl, 1); x2 = zeros(nl, 1); y1 = inf(nl, 1); y2 = zeros(nl, 1);   % caja (1-based)
    [rr, cc] = find(L > 0);                                 % solo los pixeles de piezas
    for i = 1:numel(rr)
        r = rr(i); c = cc(i); k = L(r, c);
        if c < x1(k), x1(k) = c; end
        if c > x2(k), x2(k) = c; end
        if r < y1(k), y1(k) = r; end
        if r > y2(k), y2(k) = r; end
    end
    for k = 1:nl
        ancho = x2(k) - x1(k) + 1; alto = y2(k) - y1(k) + 1;
        if ancho > 1.15 * cw
            cols = zeros(ancho, 1);                          % pixeles de la mancha por columna
            for c = x1(k):x2(k)
                for r = y1(k):y2(k)
                    if L(r, c) == k, cols(c - x1(k) + 1) = cols(c - x1(k) + 1) + 1; end
                end
            end
            for m = floor((x1(k) - 1) / cw) + 1 : floor((x2(k) - 1) / cw)
                p = piezas.cuello(cols, x1(k) - 1, cw * m);          % 0-based, como Python
                if p >= 0
                    for cc = p + 1 : p + 2
                        for r = y1(k):y2(k)
                            if L(r, cc) == k, mask(r, cc) = false; end
                        end
                    end
                end
            end
        end
        if alto > 1.15 * ch
            filas = zeros(alto, 1);
            for r = y1(k):y2(k)
                for c = x1(k):x2(k)
                    if L(r, c) == k, filas(r - y1(k) + 1) = filas(r - y1(k) + 1) + 1; end
                end
            end
            for m = floor((y1(k) - 1) / ch) + 1 : floor((y2(k) - 1) / ch)
                p = piezas.cuello(filas, y1(k) - 1, ch * m);
                if p >= 0
                    for rr = p + 1 : p + 2
                        for c = x1(k):x2(k)
                            if L(rr, c) == k, mask(rr, c) = false; end
                        end
                    end
                end
            end
        end
    end
    end

    function pos = cuello(cuenta, x0, linea)
    % Igual que vision._cuello: posicion 0-based del corte de 2 px con menos pixeles en linea +- 30;
    % empate -> el mas cercano a la linea. cuenta(1) corresponde a x0.
    pos = -1; mejor_s = inf; mejor_d = inf;
    n = numel(cuenta);
    for p = max(x0 + 1, linea - 30) : min(x0 + n - 2, linea + 30)
        s = cuenta(p - x0 + 1) + cuenta(p - x0 + 2);
        d = abs(p - linea);
        if s < mejor_s || (s == mejor_s && d < mejor_d)
            mejor_s = s; mejor_d = d; pos = p;
        end
    end
    end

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

    function r = rasgos(P, u)
    % Medidas de forma de un contorno (igual que vision.rasgos_forma en Python).
    %   relleno   = area / rectangulo minimo      solidez = area / envolvente convexa
    %   circ      = 4*pi*area / perimetro^2       vertices = lados de approxPolyDP (eps_vertices)
    %   entrantes = defectos de convexidad mas profundos que profundidad_entrante * lado mayor
    area = ocv.area(P);
    per = ocv.perimetro(P);
    idx = ocv.envolvente(P);             % una sola vez: la usan el rectangulo y la solidez
    [w, h] = ocv.rect_minimo(P, idx);
    hull = ocv.area(P(idx, :));
    prof = ocv.defectos(P, idx);
    r.area = area;
    r.relleno = 0; if w * h > 0, r.relleno = area / (w * h); end
    r.solidez = 0; if hull > 0, r.solidez = area / hull; end
    r.circ = 0; r.vertices = 0;
    if per > 0
        r.circ = 4 * pi * area / per ^ 2;
        r.vertices = size(ocv.aprox_poligono(P, u.eps_vertices * per), 1);
    end
    r.entrantes = sum(prof > u.profundidad_entrante * max(w, h));
    end

    function f = clasificar(r, u)
    % Arbol de decision (igual que vision.clasificar_forma en Python), como numero:
    % 1 cruz, 2 triangulo, 3 cuadrado, 4 circulo, 5 pentagono, 6 y.
    if r.entrantes >= u.entrantes_cruz                 % Y o cruz: decide el relleno
        if r.relleno < u.relleno_y, f = 6; else, f = 1; end
        return;
    end
    if r.relleno < u.relleno_triangulo,        f = 2; return; end
    if r.solidez < u.solidez_cruz,             f = 1; return; end
    if r.relleno >= u.relleno_cuadrado,        f = 3; return; end
    if r.vertices >= u.vertices_circulo,       f = 4; return; end
    if r.vertices <= u.vertices_pentagono,     f = 5; return; end
    if r.relleno >= u.relleno_circulo, f = 4; else, f = 5; end
    end

    function c = color(rgb)
    % Color de una mediana RGB (0-255), igual que vision.nombre_color, como numero:
    % 1 negro, 2 blanco, 3 gris, 4 rojo, 5 naranja, 6 amarillo, 7 verde, 8 cian, 9 azul,
    % 10 morado, 11 rosa.
    hsv = double(ocv.hsv(reshape(uint8(rgb), 1, 1, 3)));
    hg = hsv(1) * 2; s = hsv(2) / 255; v = hsv(3) / 255;
    if v < 0.20,                 c = 1;
    elseif s < 0.15 && v > 0.80, c = 2;
    elseif s < 0.15,             c = 3;
    elseif hg < 15 || hg >= 345, c = 4;
    elseif hg < 33,              c = 5;
    elseif hg < 70,              c = 6;
    elseif hg < 170,             c = 7;
    elseif hg < 190,             c = 8;
    elseif hg < 260,             c = 9;
    elseif hg < 300,             c = 10;
    else,                        c = 11;
    end
    end

    function [n, agudas] = contar_esquinas(P)
    % Vertices y esquinas agudas (< 120 grados), igual que vision.contar_esquinas (solo para el log).
    % Douglas-Peucker con pila en vez de recursion (mismo resultado).
    D = diff([P; P(1, :)]);
    tol = 0.01 * sum(sqrt(sum(D .^ 2, 2)));
    d0 = sqrt((P(:, 1) - P(1, 1)) .^ 2 + (P(:, 2) - P(1, 2)) .^ 2);
    [~, i2] = max(d0);
    c1 = P(1:i2, :); c2 = [P(i2:end, :); P(1, :)];
    k1 = piezas.dp_pila(c1, tol); k2 = piezas.dp_pila(c2, tol);
    V = [c1(k1, :); c2(k2, :)];
    quitar = false(size(V, 1), 1); quitar(sum(k1) + 1) = true; quitar(end) = true;
    V = V(~quitar, :);
    n = size(V, 1); agudas = 0;
    if n < 3, return; end
    a = V([2:n, 1], :) - V; b = V([n, 1:n - 1], :) - V;
    den = sqrt(sum(a .^ 2, 2)) .* sqrt(sum(b .^ 2, 2)); den(den == 0) = 1e-10;
    ang = acos(min(max(sum(a .* b, 2) ./ den, -1), 1)) * 180 / pi;
    agudas = sum(ang < 120);
    end

    function keep = dp_pila(P, tol)
    n = size(P, 1);
    keep = false(n, 1); keep(1) = true; keep(n) = true;
    if n < 3, return; end
    coder.varsize('pila', [Inf, 2], [1, 0]);
    pila = zeros(n, 2); tope = 1; pila(1, :) = [1, n];
    while tope > 0
        i0 = pila(tope, 1); i1 = pila(tope, 2); tope = tope - 1;
        keep(i0) = true; keep(i1) = true;
        if i1 - i0 < 2, continue; end
        Q = P(i0:i1, :); a = Q(1, :); ab = Q(end, :) - a; L = sqrt(ab(1) ^ 2 + ab(2) ^ 2);
        if L == 0
            d = sqrt((Q(:, 1) - a(1)) .^ 2 + (Q(:, 2) - a(2)) .^ 2);
        else
            d = abs(ab(1) * (Q(:, 2) - a(2)) - ab(2) * (Q(:, 1) - a(1))) / L;
        end
        [dmax, i] = max(d);
        if dmax > tol
            im = i0 + i - 1;
            if tope + 2 > size(pila, 1), pila = [pila; zeros(n, 2)]; end %#ok<AGROW>
            pila(tope + 1, :) = [i0, im]; pila(tope + 2, :) = [im, i1]; tope = tope + 2;
        end
    end
    end

end
end
