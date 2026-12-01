classdef ocv
% Funciones que escribimos nosotros porque MATLAB no las trae, o no dan el mismo resultado que
% OpenCV (con el que se calibraron los umbrales): color HSV, máscaras de color, contornos,
% simplificar polígonos, perímetro, centro, muescas, rectángulo mínimo y enderezar la imagen.
% Dos sí existen en MATLAB (imclose y undistortPoints), pero las nuestras dan lo mismo y son
% bastante más rápidas, así que nos quedamos con ellas.
% Se usa así: ocv.perimetro(P), ocv.cierre(mask, 13), ...
methods (Static)
    function out = hsv(rgb)
    % Pasa una imagen RGB a HSV igual que OpenCV (H de 0 a 179, S y V de 0 a 255). Usamos sus
    % mismas tablas de enteros para que los rangos de color que calibramos sigan sirviendo.
    r = int32(rgb(:,:,1)); g = int32(rgb(:,:,2)); b = int32(rgb(:,:,3));
    v = max(max(r, g), b);
    d = v - min(min(r, g), b);
    i = 1:255;
    sdiv = [0, round(255 * 4096 ./ i)];          % tabla para la saturación
    hdiv = [0, round(180 * 4096 ./ (6 * i))];    % tabla para el tono
    s = floor((double(d) .* sdiv(double(v) + 1) + 2048) / 4096);
    h = double(r - g + 4 * d);                   % si el canal más alto es el azul
    eg = (v == g);  h(eg) = double(b(eg) - r(eg) + 2 * d(eg));
    er = (v == r);  h(er) = double(g(er) - b(er));
    h = floor((h .* hdiv(double(d) + 1) + 2048) / 4096);
    h(h < 0) = h(h < 0) + 180;
    out = uint8(cat(3, h, s, double(v)));
    end

    function m = en_rango(rgb, bajos, altos)
    % Marca los píxeles cuyo color HSV cae en alguno de los rangos (una fila de bajos/altos por
    % rango). Da lo mismo que pasar todo a HSV y comparar, pero más rápido:
    % 1. Primero un filtro barato que solo descarta lo que seguro no entra: el brillo, una
    %    saturación aproximada y qué canal es el más alto (si buscamos naranja, un píxel donde
    %    manda el azul ni se revisa).
    % 2. Solo a los que pasaron les calculamos el tono y la saturación exactos.
    r = rgb(:, :, 1); g = rgb(:, :, 2); b = rgb(:, :, 3);
    v = max(max(r, g), b);
    d = v - min(min(r, g), b);                       % diferencia entre el canal más alto y el más bajo
    d255 = uint16(d) * 255; v16 = uint16(v);
    esR = r == v; esG = g == v; esB = b == v;
    cand = false(size(v));
    for k = 1:size(bajos, 1)
        lo = bajos(k, 1); hi = altos(k, 1);
        okR = (lo <= 31 && hi >= 0) || hi >= 149;    % ¿este rango de tono puede tener rojo como canal más alto?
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

    function m = cierre(m, k)
    % Cierre con un cuadrado de k x k: primero engorda la máscara y luego la adelgaza, así se
    % tapan los huecos pequeños (por ejemplo, en la cinta verde del marco).
    % Da lo mismo que imclose(m, true(k)), pero en vez de revisar los k*k vecinos de cada píxel
    % usa sumas acumuladas por columnas y por filas. En la laptop, imclose costaba +260 ms.
    m = ocv.caja(ocv.caja(m, k, false, 1), k, false, 2);
    m = ocv.caja(ocv.caja(m, k, true, 1), k, true, 2);
    end

    function out = caja(m, k, erosionar, dim)
    % Pasa una ventana de largo k por columnas (dim 1) o por filas (dim 2). Al engordar, el
    % píxel se prende si hay al menos uno prendido en la ventana; al adelgazar, solo si están
    % todos prendidos. Fuera de la imagen cuenta como apagado al engordar y prendido al adelgazar.
    a = floor(k / 2);
    [H, W] = size(m);
    if dim == 1
        P = false(H + k - 1, W);
        if erosionar, P(:) = true; end
        P(a + 1:a + H, :) = m;
        c = [zeros(1, W, 'single'); cumsum(single(P), 1)];
        n = c(k + 1:k + H, :) - c(1:H, :);              % cuántos hay prendidos en cada ventana
    else
        P = false(H, W + k - 1);
        if erosionar, P(:) = true; end
        P(:, a + 1:a + W) = m;
        c = [zeros(H, 1, 'single'), cumsum(single(P), 2)];
        n = c(:, k + 1:k + W) - c(:, 1:W);
    end
    if erosionar, out = n == k; else, out = n > 0; end
    end

    function [L, n, xs, ys, mp] = contornos(m)
    % Numera las figuras de la máscara y deja listo lo necesario para trazar su borde:
    %   mp: la máscara con un marco de un píxel apagado alrededor;
    %   (xs, ys): el primer píxel de cada figura, desde donde empieza el borde.
    [L, n] = bwlabel(m, 8);
    [xs, ys] = ocv.primer_pixel(L, n);
    mp = false(size(m) + 2);
    mp(2:end - 1, 2:end - 1) = m;
    end

    function [xs, ys] = primer_pixel(L, n)
    % El primer píxel de cada figura leyendo fila por fila, de izquierda a derecha (como lo
    % recorre OpenCV). Cuenta desde 1.
    [H, W] = size(L);
    Lt = L';                                % transpuesta: así find() avanza fila por fila
    idx = find(Lt > 0);
    lab = double(Lt(idx));
    xx = mod(idx - 1, W) + 1; yy = floor((idx - 1) / W) + 1;
    xs = zeros(n, 1); ys = zeros(n, 1);
    r = numel(lab):-1:1;                    % de atrás hacia adelante: el primero se escribe al último y se queda
    xs(lab(r)) = xx(r); ys(lab(r)) = yy(r);
    end

    function P = trazar_contorno(m, x0, y0, es_hueco, simple)
    % Camina por el borde de una figura y regresa sus puntos, en el mismo orden y desde el mismo
    % punto que OpenCV (así los vértices y las medidas salen iguales).
    %   m: la máscara con un marco de un píxel apagado alrededor.
    %   (x0, y0): dónde empezar. Para el borde de afuera, el primer píxel de la figura; para el
    %     borde de un hueco, el píxel de la figura justo a la izquierda del hueco.
    %   simple: si es true, solo guarda los puntos donde el borde cambia de dirección.
    %   P: los puntos [x y], contando desde 0.
    dx = [1, 1, 0, -1, -1, -1, 0, 1];          % las 8 direcciones posibles (0 = derecha, en sentido antihorario)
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
    if s == s_end && ~m(y1, x1)                % la figura es un solo píxel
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
    % Simplifica el contorno a un polígono con pocas esquinas (Douglas-Peucker): quita los
    % puntos que están a menos de eps de la línea entre sus vecinos. Seguimos los mismos pasos
    % que OpenCV para que el número de vértices salga igual que cuando calibramos.
    coder.varsize('Q', [Inf, 2], [1, 0]);
    coder.varsize('pila', [Inf, 2], [1, 0]);
    count = size(P, 1);
    Q = zeros(0, 2);
    if count == 0, return; end
    eps2 = eps * eps;
    pila = zeros(count + 2, 2); tope = 0; % tramos pendientes: [inicio fin], contando desde 0
    dst = zeros(count, 2); nuevo = 0;

    % 1. Buscamos dos puntos que estén más o menos lo más lejos posible entre sí.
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
    % 2. El contorno queda partido en dos tramos entre esos puntos.
    if ~le_eps
        s_ini = mod(pos, count);
        rs_ini2 = mod(rs_ini + s_ini, count);
        pila(1, :) = [rs_ini2, s_ini];           % tramo de regreso
        pila(2, :) = [s_ini, rs_ini2];           % tramo de ida
        tope = 2;
    else
        nuevo = nuevo + 1; dst(nuevo, :) = start_pt;
    end
    % 3. Cada tramo: si su punto más lejano está a más de eps, lo partimos en dos ahí.
    while tope > 0
        sl = pila(tope, :); tope = tope - 1;
        rs = sl(1);                          % valor inicial (Coder pide que siempre tenga uno)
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
            pila(tope + 1, :) = [rs, sl(2)];     % tramo de regreso
            pila(tope + 2, :) = [sl(1), rs];     % tramo de ida
            tope = tope + 2;
        end
    end
    % 4. Al final quitamos los puntos que quedaron casi en línea recta con sus vecinos.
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


    function p = perimetro(P)
    % La suma de los lados del polígono cerrado.
    if size(P, 1) < 2, p = 0; return; end
    D = P([2:end, 1], :) - P;
    p = sum(sqrt(sum(D .^ 2, 2)));
    end

    function [cx, cy] = centroide(P)
    % El centro de la figura, calculado con su contorno (como el centro de un polígono).
    x = P(:, 1); y = P(:, 2); xn = x([2:end, 1]); yn = y([2:end, 1]);
    c = x .* yn - xn .* y;
    a = sum(c) / 2;
    if a == 0, cx = NaN; cy = NaN; return; end
    cx = sum((x + xn) .* c) / (6 * a);
    cy = sum((y + yn) .* c) / (6 * a);
    end


    function prof = defectos(P, idx)
    % Qué tan hondas son las muescas de la figura (en píxeles). Para cada lado de la envolvente
    % convexa buscamos el punto del contorno más alejado de ese lado: esa distancia es la
    % profundidad de la muesca. Una cruz tiene 4 muescas hondas y un cuadrado ninguna.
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
    % Ancho y alto del rectángulo más pequeño (aunque esté girado) que encierra la figura.
    % Ese rectángulo siempre tiene un lado pegado a un lado de la envolvente convexa, así que
    % basta con probar cada lado de la envolvente y quedarnos con el de menor área.
    %   idx: los vértices de la envolvente (piezas.rasgos ya los calculó).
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


    function out = warp_perspectiva(img, M, lado, K, dist)
    % "Endereza" el tablero: arma una imagen de lado x lado vista desde arriba.
    % Para cada píxel del resultado, M nos dice dónde cae en la foto; como la foto viene con la
    % distorsión del lente, le aplicamos esa distorsión y tomamos el color de ahí (interpolando).
    % Así nunca corregimos la foto completa: solo leemos los píxeles que necesitamos.
    Mi = inv(M);
    [u, v] = meshgrid(0:lado - 1, 0:lado - 1);
    W = Mi(3,1) * u + Mi(3,2) * v + Mi(3,3);
    x = (Mi(1,1) * u + Mi(1,2) * v + Mi(1,3)) ./ W;
    y = (Mi(2,1) * u + Mi(2,2) * v + Mi(2,3)) ./ W;
    xn = (x - K(1, 3)) / K(1, 1); yn = (y - K(2, 3)) / K(2, 2);
    r2 = xn .^ 2 + yn .^ 2;
    rad = 1 + dist(1) * r2 + dist(2) * r2 .^ 2 + dist(5) * r2 .^ 3;
    xd = xn .* rad + 2 * dist(3) * xn .* yn + dist(4) * (r2 + 2 * xn .^ 2);
    yd = yn .* rad + dist(3) * (r2 + 2 * yn .^ 2) + 2 * dist(4) * xn .* yn;
    x = K(1, 1) * xd + K(1, 3); y = K(2, 2) * yd + K(2, 3);
    x = single(x + 1); y = single(y + 1);                  % +1 porque MATLAB cuenta desde 1
    out = zeros(lado, lado, size(img, 3), 'uint8');
    for c = 1:size(img, 3)
        out(:, :, c) = uint8(interp2(single(img(:, :, c)), x, y, 'linear', 0));
    end
    end


    function q = sin_distorsion(p, K, dist)
    % Le quita la distorsión del lente a unos puntos: de dónde están en la foto a dónde estarían
    % con un lente perfecto. No hay fórmula directa, así que se ajusta 20 veces (como OpenCV).
    % Da lo mismo que undistortPoints de MATLAB pero es mucho más rápida (aquí +140 ms).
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
