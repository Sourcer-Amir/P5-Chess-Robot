classdef ocv
% Traducciones de OpenCV (como cv2.*): color, mascaras, morfologia, contornos, geometria de
% contornos, perspectiva y distorsion. Uso: ocv.area(P), ocv.envolvente(P), ...
% (antes: un archivo por funcion; ver p5/matlab de 2026-11-30)
methods (Static)
    function out = hsv(rgb)
    % Igual que cv2.cvtColor(img, cv2.COLOR_RGB2HSV) para uint8 (H 0-179, S y V 0-255).
    % Traduccion de las tablas enteras de OpenCV (imgproc/src/color_hsv.simd.hpp), para que
    % los umbrales HSV de config.py sirvan sin cambios.
    r = int32(rgb(:,:,1)); g = int32(rgb(:,:,2)); b = int32(rgb(:,:,3));
    v = max(max(r, g), b);
    d = v - min(min(r, g), b);
    i = 1:255;
    sdiv = [0, round(255 * 4096 ./ i)];          % sdiv_table
    hdiv = [0, round(180 * 4096 ./ (6 * i))];    % hdiv_table180
    s = floor((double(d) .* sdiv(double(v) + 1) + 2048) / 4096);
    h = double(r - g + 4 * d);                   % caso: maximo en azul
    eg = (v == g);  h(eg) = double(b(eg) - r(eg) + 2 * d(eg));
    er = (v == r);  h(er) = double(g(er) - b(er));
    h = floor((h .* hdiv(double(d) + 1) + 2048) / 4096);
    h(h < 0) = h(h < 0) + 180;
    out = uint8(cat(3, h, s, double(v)));
    end

    function m = en_rango(rgb, bajos, altos)
    % Igual que  cv2.inRange(cvtColor(img, RGB2HSV), bajo1, alto1) | ... | (bajoN, altoN),
    % pero mas rapido. Mismas tablas enteras que ocv.hsv(resultado identico bit a bit).
    % bajos, altos: N x 3 (H 0-179, S y V 0-255).
    % 1. Descarte barato en enteros sobre toda la imagen (deja pasar de mas, nunca de menos):
    %    - brillo V dentro del rango;
    %    - saturacion aproximada: S >= Smin exige 255*d >= (Smin - 1)*v (el redondeo de la tabla
    %      de OpenCV mueve S menos de 0.53);
    %    - canal maximo compatible con el rango de tono: R max -> H en [0,30] o [150,179],
    %      G max -> [30,90], B max -> [90,150] (con 1 de holgura). Asi las casillas negras
    %      azuladas (B max) ni se miran al buscar naranja, y al buscar verde solo pasa G max.
    % 2. S y H exactos (como antes) solo en los que pasaron.
    r = rgb(:, :, 1); g = rgb(:, :, 2); b = rgb(:, :, 3);
    v = max(max(r, g), b);
    d = v - min(min(r, g), b);                       % uint8, nunca negativo
    d255 = uint16(d) * 255; v16 = uint16(v);
    esR = r == v; esG = g == v; esB = b == v;
    cand = false(size(v));
    for k = 1:size(bajos, 1)
        lo = bajos(k, 1); hi = altos(k, 1);
        okR = (lo <= 31 && hi >= 0) || hi >= 149;    % el rango de tono toca el sector de R max
        okG = lo <= 91 && hi >= 29;
        okB = lo <= 151 && hi >= 89;
        sec = false(size(v));
        if okR, sec = sec | esR; end
        if okG, sec = sec | esG; end
        if okB, sec = sec | esB; end
        cand = cand | (sec & v >= bajos(k, 3) & v <= altos(k, 3) & ...
                       d255 >= uint16(max(bajos(k, 2) - 1, 0)) * v16);
    end
    idx = find(cand);
    vi = double(v(idx)); di = double(d(idx));
    i = 1:255;
    sdiv = [0, round(255 * 4096 ./ i)];
    hdiv = [0, round(180 * 4096 ./ (6 * i))];
    s = floor((di .* sdiv(vi + 1)' + 2048) / 4096);
    okS = false(size(idx));
    for k = 1:size(bajos, 1)
        okS = okS | (s >= bajos(k, 2) & s <= altos(k, 2) & vi >= bajos(k, 3) & vi <= altos(k, 3));
    end
    idx = idx(okS); vi = vi(okS); di = di(okS); s = s(okS);
    ri = double(r(idx)); gi = double(g(idx)); bi = double(b(idx));
    h = ri - gi + 4 * di;
    eg = vi == gi; h(eg) = bi(eg) - ri(eg) + 2 * di(eg);
    er = vi == ri; h(er) = gi(er) - bi(er);
    h = floor((h .* hdiv(di + 1)' + 2048) / 4096);
    h(h < 0) = h(h < 0) + 180;
    ok = false(size(idx));
    for k = 1:size(bajos, 1)
        ok = ok | (h >= bajos(k, 1) & h <= altos(k, 1) & s >= bajos(k, 2) & s <= altos(k, 2) & ...
                   vi >= bajos(k, 3) & vi <= altos(k, 3));
    end
    m = false(size(v));
    m(idx(ok)) = true;
    end

    function m = morf(m, se, erosionar)
    % Dilatacion (erosionar = false) o erosion (true) binaria, como cv2.dilate / cv2.erode
    % (ancla al centro). Fuera de la imagen: 0 al dilatar, 1 al erosionar (igual que OpenCV).
    % Elemento rectangular lleno: por filas y columnas con sumas acumuladas (4 pasadas).
    [kh, kw] = size(se);
    if all(se(:))
        m = ocv.caja_columnas(ocv.caja_filas(m, kh, erosionar), kw, erosionar);
        return;
    end
    ay = floor(kh / 2); ax = floor(kw / 2);
    [H, W] = size(m);
    P = false(H + kh - 1, W + kw - 1);
    if erosionar, P(:) = true; end
    P(ay + 1:ay + H, ax + 1:ax + W) = m;
    out = false(H, W);
    if erosionar, out(:) = true; end
    for dy = 1:kh
        for dx = 1:kw
            if ~se(dy, dx), continue; end
            if erosionar
                out = out & P(dy:dy + H - 1, dx:dx + W - 1);
            else
                out = out | P(kh - dy + 1:kh - dy + H, kw - dx + 1:kw - dx + W);
            end
        end
    end
    m = out;
    end

    function out = caja_filas(m, k, erosionar)
    % Ventana vertical de largo k (ancla floor(k/2)), con sumas acumuladas.
    a = floor(k / 2);
    [H, W] = size(m);
    P = false(H + k - 1, W);
    if erosionar, P(:) = true; end
    P(a + 1:a + H, :) = m;
    c = [zeros(1, W, 'single'); cumsum(single(P), 1)];
    n = c(k + 1:k + H, :) - c(1:H, :);                  % pixeles encendidos en la ventana
    if erosionar, out = n == k; else, out = n > 0; end
    end

    function out = caja_columnas(m, k, erosionar)
    % Ventana horizontal de largo k (ancla floor(k/2)), con sumas acumuladas.
    a = floor(k / 2);
    [H, W] = size(m);
    P = false(H, W + k - 1);
    if erosionar, P(:) = true; end
    P(:, a + 1:a + W) = m;
    c = [zeros(H, 1, 'single'), cumsum(single(P), 2)];
    n = c(:, k + 1:k + W) - c(:, 1:W);
    if erosionar, out = n == k; else, out = n > 0; end
    end

    function [L, n, xs, ys, cuenta, mp] = contornos(m)
    % Etiqueta las figuras (8-conexas) de la mascara y prepara lo necesario para trazar su
    % borde externo con ocv.trazar_contorno(mp, xs(k)+1, ys(k)+1, false, ...):
    % mp = mascara con un pixel de ceros alrededor; (xs, ys) primer pixel de cada figura.
    [L, n] = bwlabel(m, 8);
    [xs, ys, cuenta] = ocv.primer_pixel(L, n);
    mp = false(size(m) + 2);
    mp(2:end - 1, 2:end - 1) = m;
    end

    function [xs, ys, cuenta] = primer_pixel(L, n)
    % Para cada etiqueta 1..n de L: su primer pixel en orden de lectura (fila por fila, como
    % recorre OpenCV) y cuantos pixeles tiene. xs, ys desde 1.
    [H, W] = size(L);
    Lt = L';                                % al trasponer, find() recorre fila por fila
    idx = find(Lt > 0);
    lab = double(Lt(idx));
    xx = mod(idx - 1, W) + 1; yy = floor((idx - 1) / W) + 1;
    xs = zeros(n, 1); ys = zeros(n, 1);
    r = numel(lab):-1:1;                    % al revisar al reves, el primero en orden queda al final
    xs(lab(r)) = xx(r); ys(lab(r)) = yy(r);
    cuenta = accumarray(lab, 1, [n, 1]);
    end

    function P = trazar_contorno(m, x0, y0, es_hueco, simple)
    % Sigue un borde como cv2.findContours (icvFetchContour, imgproc/src/contours.cpp):
    % mismo punto inicial, mismo sentido y mismos puntos.
    % m: mascara logica CON un pixel de ceros alrededor. (x0, y0): pixel inicial en m (desde 1):
    %   borde externo -> primer pixel de la figura en orden de lectura;
    %   borde de hueco -> el pixel de la figura justo a la izquierda del primer pixel del hueco.
    % simple = true: solo los puntos donde cambia la direccion (CHAIN_APPROX_SIMPLE).
    % P: puntos [x y] en coordenadas de la imagen original de OpenCV (desde 0).
    dx = [1, 1, 0, -1, -1, -1, 0, 1];          % codigos de cadena 0..7 (icvCodeDeltas)
    dy = [0, -1, -1, -1, 0, 1, 1, 1];
    coder.varsize('P', [Inf, 2], [1, 0]);
    cap = 1024; P = zeros(cap, 2); n = 0;
    if es_hueco, s = 0; else, s = 4; end
    s_end = s;
    x1 = x0; y1 = y0;
    while true
        s = mod(s - 1, 8);
        x1 = x0 + dx(s + 1); y1 = y0 + dy(s + 1);
        if m(y1, x1) || s == s_end, break; end
    end
    if s == s_end && ~m(y1, x1)                % un solo pixel
        P = [x0 - 2, y0 - 2];
        return;
    end
    x3 = x0; y3 = y0; px = x0; py = y0;
    prev_s = bitxor(s, 4);
    while true
        s_end = s;
        x4 = x3; y4 = y3;
        while s < 15
            s = s + 1;
            x4 = x3 + dx(mod(s, 8) + 1); y4 = y3 + dy(mod(s, 8) + 1);
            if m(y4, x4), break; end
        end
        s = mod(s, 8);
        if ~simple || s ~= prev_s
            if n == cap, P = [P; zeros(cap, 2)]; cap = 2 * cap; end %#ok<AGROW>
            n = n + 1; P(n, 1) = px - 2; P(n, 2) = py - 2;
            prev_s = s;
        end
        px = px + dx(s + 1); py = py + dy(s + 1);
        if x4 == x0 && y4 == y0 && x3 == x1 && y3 == y1, break; end
        x3 = x4; y3 = y4;
        s = mod(s + 4, 8);
    end
    P = P(1:n, :);
    end

    function Q = aprox_poligono(P, eps)
    % cv2.approxPolyDP(P, eps, closed=True). Traduccion linea por linea de approxPolyDP_
    % (imgproc/src/approx.cpp, OpenCV 4.x): Douglas-Peucker con el mismo punto de inicio,
    % la misma pila y la misma limpieza final, para que el numero de vertices coincida.
    coder.varsize('Q', [Inf, 2], [1, 0]);
    coder.varsize('pila', [Inf, 2], [1, 0]);
    count = size(P, 1);
    Q = zeros(0, 2);
    if count == 0, return; end
    eps2 = eps * eps;
    pila = zeros(count + 2, 2); tope = 0; % filas [inicio fin], indices desde 0
    dst = zeros(count, 2); nuevo = 0;

    % 1. dos puntos aproximadamente mas lejanos (3 iteraciones)
    pos = 0; rs_ini = 0; le_eps = false; start_pt = P(1, :);
    for it = 1:3
        pos = mod(pos + rs_ini, count);
        start_pt = P(pos + 1, :); pos = mod(pos + 1, count);
        max_d = 0;
        for j = 1:count - 1
            pt = P(pos + 1, :); pos = mod(pos + 1, count);
            d = sum((pt - start_pt) .^ 2);
            if d > max_d, max_d = d; rs_ini = j; end
        end
        le_eps = max_d <= eps2;
    end
    % 2. pila inicial
    if ~le_eps
        s_ini = mod(pos, count);
        rs_ini2 = mod(rs_ini + s_ini, count);
        pila(1, :) = [rs_ini2, s_ini];           % right_slice
        pila(2, :) = [s_ini, rs_ini2];           % slice
        tope = 2;
    else
        nuevo = nuevo + 1; dst(nuevo, :) = start_pt;
    end
    % 3. proceso recursivo
    while tope > 0
        sl = pila(tope, :); tope = tope - 1;
        rs = sl(1);                          % definido en todos los caminos (Coder)
        end_pt = P(sl(2) + 1, :);
        pos = sl(1);
        start_pt = P(pos + 1, :); pos = mod(pos + 1, count);
        if pos ~= sl(2)
            dx = end_pt(1) - start_pt(1); dy = end_pt(2) - start_pt(2);
            seg2 = dx * dx + dy * dy;
            max_m = 0;
            while pos ~= sl(2)
                pt = P(pos + 1, :); pos = mod(pos + 1, count);
                proy = (pt(1) - start_pt(1)) * dx + (pt(2) - start_pt(2)) * dy;
                if proy < 0
                    dm = sum((pt - start_pt) .^ 2) * seg2;
                elseif proy > seg2
                    dm = sum((pt - end_pt) .^ 2) * seg2;
                else
                    dd = (pt(2) - start_pt(2)) * dx - (pt(1) - start_pt(1)) * dy;
                    dm = dd * dd;
                end
                if dm > max_m, max_m = dm; rs = mod(pos + count - 1, count); end
            end
            le_eps = ~(max_m > eps2 * seg2);
        else
            le_eps = true;
            start_pt = P(sl(1) + 1, :);
        end
        if le_eps
            nuevo = nuevo + 1; dst(nuevo, :) = start_pt;
        else
            if tope + 2 > size(pila, 1), pila = [pila; zeros(count, 2)]; end %#ok<AGROW>
            pila(tope + 1, :) = [rs, sl(2)];     % right_slice
            pila(tope + 2, :) = [sl(1), rs];     % slice
            tope = tope + 2;
        end
    end
    % 4. limpieza final: quitar puntos sobre lineas casi rectas
    count = nuevo; nc = nuevo;
    pos = count - 1;
    start_pt = dst(pos + 1, :); pos = mod(pos + 1, count);
    wpos = pos;
    pt = dst(pos + 1, :); pos = mod(pos + 1, count);
    i = 0;
    while i < count && nc > 2
        end_pt = dst(pos + 1, :); pos = mod(pos + 1, count);
        dx = end_pt(1) - start_pt(1); dy = end_pt(2) - start_pt(2);
        dist = abs((pt(1) - start_pt(1)) * dy - (pt(2) - start_pt(2)) * dx);
        sip = (pt(1) - start_pt(1)) * (end_pt(1) - pt(1)) + (pt(2) - start_pt(2)) * (end_pt(2) - pt(2));
        if dist * dist <= 0.5 * eps2 * (dx * dx + dy * dy) && dx ~= 0 && dy ~= 0 && sip >= 0
            nc = nc - 1;
            start_pt = end_pt; dst(wpos + 1, :) = end_pt;
            wpos = mod(wpos + 1, count);
            pt = dst(pos + 1, :); pos = mod(pos + 1, count);
            i = i + 2;
            continue;
        end
        start_pt = pt; dst(wpos + 1, :) = pt;
        wpos = mod(wpos + 1, count);
        pt = end_pt;
        i = i + 1;
    end
    Q = dst(1:nc, :);
    end

    function a = area(P)
    % cv2.contourArea: area del poligono (formula del cordon), sin signo.
    if size(P, 1) < 3, a = 0; return; end
    x = P(:, 1); y = P(:, 2);
    a = abs(sum(x .* y([2:end, 1]) - x([2:end, 1]) .* y)) / 2;
    end

    function p = perimetro(P)
    % cv2.arcLength(P, True): perimetro del poligono cerrado.
    if size(P, 1) < 2, p = 0; return; end
    D = P([2:end, 1], :) - P;
    p = sum(sqrt(sum(D .^ 2, 2)));
    end

    function [cx, cy, a] = centroide(P)
    % Centroide con cv2.moments del contorno (momentos del poligono, no de los pixeles).
    x = P(:, 1); y = P(:, 2); xn = x([2:end, 1]); yn = y([2:end, 1]);
    c = x .* yn - xn .* y;
    a = sum(c) / 2;
    if a == 0, cx = NaN; cy = NaN; return; end
    cx = sum((x + xn) .* c) / (6 * a);
    cy = sum((y + yn) .* c) / (6 * a);
    end

    function idx = envolvente(P)
    % Indices (en P, desde 1) de los vertices de la envolvente convexa, en el orden del
    % contorno. Equivale a cv2.convexHull(P, returnPoints=False) sin puntos colineales.
    % (Cadena monotona de Andrew.)
    n = size(P, 1);
    if n < 3, idx = (1:n)'; return; end
    [~, ord] = sortrows([P, (1:n)']);
    pila = zeros(2 * n, 1); k = 0;
    for pasada = 1:2                       % 1: mitad inferior, 2: mitad superior
        base = k;
        for t = 1:n
            if pasada == 1, i = ord(t); else, i = ord(n - t + 1); end
            while k >= base + 2
                o = pila(k - 1); a = pila(k);         % giro (o, a, i) en linea: sin llamadas
                if (P(a, 1) - P(o, 1)) * (P(i, 2) - P(o, 2)) - (P(a, 2) - P(o, 2)) * (P(i, 1) - P(o, 1)) > 0
                    break;
                end
                k = k - 1;
            end
            k = k + 1; pila(k) = i;
        end
        k = k - 1;                         % el ultimo se repite como primero de la otra mitad
    end
    idx = sort(pila(1:k));
    if numel(idx) > 1                      % sin repetidos (contornos con puntos duplicados)
        idx = idx([true; diff(idx) ~= 0]);
    end
    end

    function prof = defectos(P, idx)
    % Profundidad (px) de cada defecto de convexidad, como cv2.convexityDefects (columna 3 / 256).
    % Para cada arista de la envolvente, el punto del contorno mas alejado de ella entre sus
    % dos vertices (imgproc/src/convhull.cpp). Solo se devuelven los defectos con profundidad > 0.
    n = size(P, 1); m = numel(idx);
    coder.varsize('prof', [Inf, 1], [1, 0]);
    prof = zeros(0, 1);
    if n <= 3 || m < 3, return; end
    buf = zeros(m, 1); nd = 0;
    for k = 1:m
        a = idx(k); b = idx(mod(k, m) + 1);
        p0 = P(a, :); d0 = P(b, :) - p0;
        L = norm(d0);
        if b > a, j = (a + 1:b - 1)'; else, j = [(a + 1:n)'; (1:b - 1)']; end
        if isempty(j) || L == 0, continue; end
        dist = abs(-d0(2) * (P(j, 1) - p0(1)) + d0(1) * (P(j, 2) - p0(2))) / L;
        dmax = max(dist);
        if dmax > 0, nd = nd + 1; buf(nd) = round(dmax * 256) / 256; end
    end
    prof = buf(1:nd);
    end

    function [w, h] = rect_minimo(P, idx)
    % Lados (w, h) del rectangulo de area minima, como cv2.minAreaRect(P)[1].
    % El rectangulo minimo siempre tiene un lado sobre una arista de la envolvente
    % (rotating calipers, imgproc/src/rotcalipers.cpp): se prueba cada arista.
    % idx: vertices de la envolvente (ocv.envolvente(P)); rasgos_forma ya los tiene.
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

    function M = transformacion_perspectiva(src, dst)
    % cv2.getPerspectiveTransform: homografia 3x3 que lleva 4 puntos src a 4 puntos dst (filas [x y]).
    A = zeros(8); b = zeros(8, 1);
    for i = 1:4
        x = src(i, 1); y = src(i, 2); u = dst(i, 1); v = dst(i, 2);
        A(i, :)     = [x, y, 1, 0, 0, 0, -x * u, -y * u];
        A(i + 4, :) = [0, 0, 0, x, y, 1, -x * v, -y * v];
        b(i) = u; b(i + 4) = v;
    end
    m = A \ b;
    M = [m(1:3)'; m(4:6)'; m(7:8)', 1];
    end

    function out = warp_perspectiva(img, M, lado, K, dist)
    % cv2.warpPerspective(img, M, (lado, lado)) con interpolacion bilineal y borde negro.
    % Si se dan K y dist, img es la imagen CRUDA (con distorsion) y M esta en coordenadas de la
    % imagen corregida: cada pixel se busca directo en la cruda (= cv2.remap + warpPerspective,
    % pero con una sola interpolacion y sin corregir la imagen completa).
    Mi = inv(M);
    [u, v] = meshgrid(0:lado - 1, 0:lado - 1);
    W = Mi(3,1) * u + Mi(3,2) * v + Mi(3,3);
    x = (Mi(1,1) * u + Mi(1,2) * v + Mi(1,3)) ./ W;
    y = (Mi(2,1) * u + Mi(2,2) * v + Mi(2,3)) ./ W;
    if nargin >= 5 && any(dist ~= 0)
        xn = (x - K(1, 3)) / K(1, 1); yn = (y - K(2, 3)) / K(2, 2);
        r2 = xn .^ 2 + yn .^ 2;
        rad = 1 + dist(1) * r2 + dist(2) * r2 .^ 2 + dist(5) * r2 .^ 3;
        xd = xn .* rad + 2 * dist(3) * xn .* yn + dist(4) * (r2 + 2 * xn .^ 2);
        yd = yn .* rad + dist(3) * (r2 + 2 * yn .^ 2) + 2 * dist(4) * xn .* yn;
        x = K(1, 1) * xd + K(1, 3); y = K(2, 2) * yd + K(2, 3);
    end
    x = single(x + 1); y = single(y + 1);                  % +1: indices de MATLAB
    out = zeros(lado, lado, size(img, 3), 'uint8');
    for c = 1:size(img, 3)
        out(:, :, c) = uint8(interp2(single(img(:, :, c)), x, y, 'linear', 0));
    end
    end

    function q = sin_distorsion(p, K, dist)
    % Como cv2.undistortPoints(p, K, dist, P=K): de pixeles de la imagen cruda (con distorsion)
    % a pixeles de la imagen corregida. p: N x 2. Iteracion de punto fijo (como OpenCV).
    if all(dist == 0), q = p; return; end
    xd = (p(:, 1) - K(1, 3)) / K(1, 1); yd = (p(:, 2) - K(2, 3)) / K(2, 2);
    x = xd; y = yd;
    for it = 1:20
        r2 = x .^ 2 + y .^ 2;
        rad = 1 + dist(1) * r2 + dist(2) * r2 .^ 2 + dist(5) * r2 .^ 3;
        dx = 2 * dist(3) * x .* y + dist(4) * (r2 + 2 * x .^ 2);
        dy = dist(3) * (r2 + 2 * y .^ 2) + 2 * dist(4) * x .* y;
        x = (xd - dx) ./ rad; y = (yd - dy) ./ rad;
    end
    q = [x * K(1, 1) + K(1, 3), y * K(2, 2) + K(2, 3)];
    end

end
end
