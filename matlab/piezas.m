classdef piezas
% Las piezas en el plano rectificado: mascaras, separar pegadas, rasgos de forma, clasificacion
% y color. Uso: piezas.analizar(plano, umbrales), ...
methods (Static)
    function [n, datos, cont_xy, cont_ini, cont_n] = analizar(plano, u)
    % Mascara naranja + azul, relleno de huecos, quita manchas de area < 200, apertura 5x5, separa
    % piezas pegadas y, por cada figura, su color, sus rasgos, su forma y su casilla.
    % plano: imagen rectificada RGB uint8. u: umbrales.
    % n: piezas encontradas (maximo MAXP). datos (MAXP x 6), una fila por pieza:
    %   [fila col forma cx cy color]
    %   fila y col desde 0; forma: 1 cruz 2 triangulo 3 cuadrado 4 circulo
    %   5 pentagono 6 y; color (piezas.color): 4 rojo 5 naranja 6 amarillo 9 azul.
    % Contornos (para dibujar): pieza k = cont_xy(cont_ini(k) : cont_ini(k)+cont_n(k)-1, :).
    MAXP = 32;
    [h, w, ~] = size(plano);
    ch = floor(h / 8); cw = floor(w / 8);
    mask = ocv.en_rango(plano, [0 100 60; 172 100 60], [35 255 255; 180 255 255]);
    % Azul aparte: puntaje B - max(R, G) (casillas negras 27-38, blancas 0-29, piezas 100-158).
    % El umbral se ajusta a la luz: t = valor que alcanza el 0.2 % mas azul, umbral = floor(0.6 t) entre 60 y 130. Un umbral fijo
    % unia dos peones azules a 4 mm (el difuminado entre ellos da 65-87) o perdia piezas con poca luz.
    % Antes de juntarla se quitan las manchas de mas de 2 casillas (casillas negras azuladas que se
    % tocan por las esquinas harian que el relleno de huecos se tragara tambien a las naranjas).
    pa = int16(plano(:, :, 3)) - max(int16(plano(:, :, 1)), int16(plano(:, :, 2)));
    cnt_a = accumarray(double(pa(:)) + 256, 1, [511, 1]);
    acum = cumsum(cnt_a(end:-1:1));
    ia = find(acum >= ceil(0.002 * numel(pa)), 1);
    t_a = 255 - (ia(1) - 1);
    ua = min(130, max(60, floor(t_a * 6 / 10)));
    azul = pa >= ua;
    [La, na] = bwlabel(azul, 8);
    if na > 0
        cnt = accumarray(double(La(La > 0)), 1, [na, 1]);
        grande = [false; cnt > 2 * ch * cw];
        azul(grande(La + 1)) = false;
    end
    mask = mask | azul;
    mask = piezas.rellenar_huecos(mask);
    [L, nf, xs, ys, mp] = ocv.contornos(mask);
    borrar = false(nf + 1, 1);
    for k = 1:nf
        P = ocv.trazar_contorno(mp, xs(k) + 1, ys(k) + 1, false, true);
        if ocv.area(P) < 200, borrar(k + 1) = true; end
    end
    mask(borrar(L + 1)) = false;
    elipse = logical([0 0 1 0 0; 1 1 1 1 1; 1 1 1 1 1; 1 1 1 1 1; 0 0 1 0 0]);  % MORPH_ELLIPSE 5x5
    mask = ocv.morf(ocv.morf(mask, elipse, true), elipse, false);
    mask = piezas.separar_pegadas(mask, ch, cw);

    [L, nf, xs, ys, mp] = ocv.contornos(mask);
    % caja de cada figura en UNA pasada por sus pixeles (antes: find(L == k) por figura = recorrer
    % el plano completo 32 veces)
    bx1 = inf(nf, 1); bx2 = zeros(nf, 1); by1 = inf(nf, 1); by2 = zeros(nf, 1);
    [rr, cc] = find(L > 0);
    for i = 1:numel(rr)
        q = L(rr(i), cc(i));
        if cc(i) < bx1(q), bx1(q) = cc(i); end
        if cc(i) > bx2(q), bx2(q) = cc(i); end
        if rr(i) < by1(q), by1(q) = rr(i); end
        if rr(i) > by2(q), by2(q) = rr(i); end
    end
    n = 0; datos = zeros(MAXP, 6);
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
        y1 = by1(k); y2 = by2(k); x1 = bx1(k); x2 = bx2(k);      % recorte de la figura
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
        n = n + 1;
        datos(n, :) = [min(max(floor(fix(cy) / ch), 0), 7), min(max(floor(fix(cx) / cw), 0), 7), ...
                       forma, cx, cy, color];
        cont_ini(n) = size(cont_xy, 1) + 1; cont_n(n) = size(P, 1);
        cont_xy = [cont_xy; P]; %#ok<AGROW>
    end
    end

    function mask = separar_pegadas(mask, ch, cw)
    % Dos piezas vecinas que se tocan salen como una sola mancha
    % (p. ej. Rey y Dama azules: se leia una "y"). Ninguna pieza sola pasa de ~85 px y una casilla
    % mide 100, asi que una mancha de mas de 1.15 casillas de ancho (o alto) son dos piezas. Solo esa
    % se corta (2 px) en su parte mas angosta a +-30 px de la linea de casilla que la atraviesa: ahi
    % se tocan. Cortar justo en la linea dejaba pegado al vecino el pedazo que se sale de su casilla.
    % cuello trabaja en coordenadas 0-based (x0); aqui x = x0 + 1.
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
                p = piezas.cuello(cols, x1(k) - 1, cw * m);          % 0-based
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
    % Posicion 0-based del corte de 2 px con menos pixeles en linea +- 30;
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
    % Medidas de forma de un contorno.
    %   relleno   = area / rectangulo minimo      solidez = area / envolvente convexa
    %   vertices  = lados de approxPolyDP (eps_vertices)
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
    r.vertices = 0;
    if per > 0
        r.vertices = size(ocv.aprox_poligono(P, u.eps_vertices * per), 1);
    end
    r.entrantes = sum(prof > u.profundidad_entrante * max(w, h));
    end

    function f = clasificar(r, u)
    % Arbol de decision, como numero:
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
    % Color de una mediana RGB (0-255), como numero:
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

end
end
