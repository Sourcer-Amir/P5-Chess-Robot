function Q = ocv_aprox_poligono(P, eps)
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
