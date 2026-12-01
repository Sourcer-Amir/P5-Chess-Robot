classdef piezas
% Todo lo que tiene que ver con las piezas en el tablero enderezado: encontrarlas, separar las
% que se tocan, medir su forma, decidir qué figura son y de qué color.
% Se usa así: piezas.analizar(plano, umbrales), piezas.color(rgb), ...
methods (Static)
    function [n, datos, cont_xy, cont_ini, cont_n] = analizar(plano, u)
    % Busca las piezas en el tablero enderezado (plano, 800x800) y regresa, por cada una, en
    % qué casilla está, qué figura es y de qué color.
    %   u: los umbrales de forma (vienen de parametros_pi).
    %   n: cuántas piezas encontró (máximo 32).
    %   datos: una fila por pieza con [fila col forma cx cy color]
    %     fila y col empiezan en 0; cx, cy es el centro en píxeles.
    %     forma: 1 cruz, 2 triángulo, 3 cuadrado, 4 círculo, 5 pentágono, 6 Y.
    %     color: 4 rojo, 5 naranja, 6 amarillo, 9 azul.
    %   cont_xy, cont_ini, cont_n: los contornos, solo para dibujarlos. El de la pieza k es
    %     cont_xy(cont_ini(k) : cont_ini(k)+cont_n(k)-1, :).
    MAXP = 32;
    [h, w, ~] = size(plano);
    ch = floor(h / 8); cw = floor(w / 8);              % tamaño de una casilla
    % Primero lo naranja/rojo/amarillo, por rangos de color HSV.
    mask = ocv.en_rango(plano, [0 100 60; 172 100 60], [35 255 255; 180 255 255]);
    % Separamos lo azul con su propio umbral porque la luz cambia: a cada píxel le damos un
    % puntaje "qué tan azul es" (B menos el mayor de R y G), tomamos el valor que alcanza el
    % 0.2 % más azul de la imagen y usamos el 60 % de ese valor (entre 60 y 130). Con un umbral
    % fijo, dos peones azules muy juntos salían pegados o con poca luz se perdían piezas.
    pa = int16(plano(:, :, 3)) - max(int16(plano(:, :, 1)), int16(plano(:, :, 2)));
    cnt_a = accumarray(double(pa(:)) + 256, 1, [511, 1]);
    acum = cumsum(cnt_a(end:-1:1));
    ia = find(acum >= ceil(0.002 * numel(pa)), 1);
    t_a = 255 - (ia(1) - 1);
    ua = min(130, max(60, floor(t_a * 6 / 10)));
    azul = pa >= ua;
    % Quitamos las manchas azules enormes (más de 2 casillas): son casillas negras que con la
    % luz se ven azuladas. Si las dejáramos, al rellenar huecos se tragarían piezas.
    [La, na] = bwlabel(azul, 8);
    if na > 0
        cnt = accumarray(double(La(La > 0)), 1, [na, 1]);
        grande = [false; cnt > 2 * ch * cw];
        azul(grande(La + 1)) = false;
    end
    mask = mask | azul;
    % Rellenamos los huecos (el dibujo de la figura) y borramos las manchitas de ruido.
    mask = imfill(mask, 4, 'holes');
    [L, nf, xs, ys, mp] = ocv.contornos(mask);
    borrar = false(nf + 1, 1);
    for k = 1:nf
        P = ocv.trazar_contorno(mp, xs(k) + 1, ys(k) + 1, false, true);
        if polyarea(P(:, 1), P(:, 2)) < 200, borrar(k + 1) = true; end
    end
    mask(borrar(L + 1)) = false;
    % Una apertura con una elipse pequeña suaviza los bordes y quita puentes delgados.
    elipse = logical([0 0 1 0 0; 1 1 1 1 1; 1 1 1 1 1; 1 1 1 1 1; 0 0 1 0 0]);
    mask = imopen(mask, elipse);
    mask = piezas.separar_pegadas(mask, ch, cw);

    [L, nf, xs, ys, mp] = ocv.contornos(mask);
    % La caja (rectángulo que la encierra) de cada figura, recorriendo los píxeles una sola vez.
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
        area = polyarea(P(:, 1), P(:, 2)); per = ocv.perimetro(P);
        if area == 0 || per == 0, continue; end
        % Una pieza mide como mucho ~6400 px² y una casilla ~10000. Algo más grande que 0.8
        % casillas no es pieza (suele ser una casilla negra que se ve azulada).
        if area > 0.8 * ch * cw, continue; end
        y1 = by1(k); y2 = by2(k); x1 = bx1(k); x2 = bx2(k);
        dentro = imfill(L(y1:y2, x1:x2) == k, 4, 'holes');           % la figura completa
        % El color de la pieza es la mediana de sus píxeles (aguanta reflejos y sombras).
        med = zeros(1, 3);
        for c = 1:3
            canal = plano(y1:y2, x1:x2, c);
            med(c) = floor(median(double(canal(dentro))));
        end
        color = piezas.color(med);
        if ~(color >= 4 && color <= 6) && color ~= 9, continue; end   % solo naranjas o azules
        r = piezas.rasgos(P, u);
        forma = piezas.clasificar(r, u);
        [cx, cy] = ocv.centroide(P);
        if isnan(cx), continue; end
        n = n + 1;
        % La casilla sale de dividir el centro entre el tamaño de una casilla (0 a 7).
        datos(n, :) = [min(max(floor(fix(cy) / ch), 0), 7), min(max(floor(fix(cx) / cw), 0), 7), ...
                       forma, cx, cy, color];
        cont_ini(n) = size(cont_xy, 1) + 1; cont_n(n) = size(P, 1);
        cont_xy = [cont_xy; P]; %#ok<AGROW>
    end
    end

    function mask = separar_pegadas(mask, ch, cw)
    % Cuando dos piezas vecinas se tocan salen como una sola mancha (por ejemplo, Rey y Dama
    % azules se leían como una "Y"). Ninguna pieza mide más de ~85 px y una casilla mide 100,
    % así que si una mancha mide más de 1.15 casillas de ancho o de alto, son dos piezas.
    % La cortamos (2 px) en su parte más angosta cerca de la línea entre casillas, que es
    % justo donde se tocan.
    [L, nl] = bwlabel(mask, 8);
    if nl == 0, return; end
    % La caja de cada mancha.
    x1 = inf(nl, 1); x2 = zeros(nl, 1); y1 = inf(nl, 1); y2 = zeros(nl, 1);
    [rr, cc] = find(L > 0);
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
            % Demasiado ancha: contamos sus píxeles por columna y cortamos en el "cuello".
            cols = zeros(ancho, 1);
            for c = x1(k):x2(k)
                for r = y1(k):y2(k)
                    if L(r, c) == k, cols(c - x1(k) + 1) = cols(c - x1(k) + 1) + 1; end
                end
            end
            for m = floor((x1(k) - 1) / cw) + 1 : floor((x2(k) - 1) / cw)
                p = piezas.cuello(cols, x1(k) - 1, cw * m);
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
            % Demasiado alta: lo mismo pero por filas.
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
    % Dónde cortar: el par de columnas (o filas) con menos píxeles a ±30 px de la línea entre
    % casillas. Si hay empate, el más cercano a la línea. Cuenta desde 0; cuenta(1) es x0.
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


    function r = rasgos(P, u)
    % Las medidas que usamos para reconocer la figura a partir de su contorno:
    %   relleno:   qué tanto llena su rectángulo mínimo (un cuadrado ~1, un triángulo ~0.5).
    %   solidez:   qué tanto llena su envolvente convexa (la cruz y la Y tienen huecos).
    %   vértices:  cuántas esquinas tiene al simplificarla a un polígono.
    %   entrantes: cuántas "muescas" hondas tiene (la cruz tiene 4, la Y tiene 3).
    area = polyarea(P(:, 1), P(:, 2));
    per = ocv.perimetro(P);
    % La envolvente convexa una sola vez: la usan el rectángulo mínimo, la solidez y las muescas.
    idx = unique(convhull(P(:, 1), P(:, 2)));
    [w, h] = ocv.rect_minimo(P, idx);
    hull = polyarea(P(idx, 1), P(idx, 2));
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
    % El árbol de decisión que convierte las medidas en una figura:
    % 1 cruz, 2 triángulo, 3 cuadrado, 4 círculo, 5 pentágono, 6 Y.
    if r.entrantes >= u.entrantes_cruz                 % tiene muescas: es Y o cruz
        if r.relleno < u.relleno_y, f = 6; else, f = 1; end
        return;
    end
    if r.relleno < u.relleno_triangulo,        f = 2; return; end
    if r.solidez < u.solidez_cruz,             f = 1; return; end
    if r.relleno >= u.relleno_cuadrado,        f = 3; return; end
    if r.vertices >= u.vertices_circulo,       f = 4; return; end
    if r.vertices <= u.vertices_pentagono,     f = 5; return; end
    if r.relleno >= u.relleno_circulo, f = 4; else, f = 5; end   % entre círculo y pentágono
    end

    function c = color(rgb)
    % Le pone nombre a un color RGB (0-255) según su tono, saturación y brillo:
    % 1 negro, 2 blanco, 3 gris, 4 rojo, 5 naranja, 6 amarillo, 7 verde, 8 cian, 9 azul,
    % 10 morado, 11 rosa.
    hsv = double(ocv.hsv(reshape(uint8(rgb), 1, 1, 3)));
    hg = hsv(1) * 2; s = hsv(2) / 255; v = hsv(3) / 255;      % tono en grados (0-360)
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
