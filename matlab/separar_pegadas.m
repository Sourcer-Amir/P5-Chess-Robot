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
            p = cuello(cols, x1(k) - 1, cw * m);          % 0-based, como Python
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
            p = cuello(filas, y1(k) - 1, ch * m);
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
