function [M, encontrado, mask] = homografia_verde(rgb, lado, verde_bajo, verde_alto, K, dist, desp)
% Igual que vision.obtener_homografia_por_color: mascara del marco verde, contornos con su
% jerarquia (RETR_TREE, CHAIN_APPROX_SIMPLE), el cuadrilatero interno mas grande y la
% homografia imagen -> plano lado x lado. rgb: imagen uint8 RGB.
% Si dist no es cero, rgb es la imagen cruda: la mascara se calcula en ella y cada contorno se
% pasa a la imagen corregida antes de buscar el cuadrilatero (M queda en coordenadas de la
% imagen corregida). Asi no hay que corregir la imagen completa.
% desp = [dx dy]: si rgb es una ventana recortada de la imagen, su esquina sup-izq (0-based)
% en la imagen completa; los contornos se pasan a coordenadas completas antes de todo lo demas.
% encontrado = false si no hay marco (M = eye(3) en ese caso).
mask = hsv_mascara(rgb, verde_bajo, verde_alto);
k13 = true(13);           % MORPH_CLOSE 7x7 con iterations=2 = 13x13 (OpenCV agranda el rectangulo)
mask = morf(morf(mask, k13, false), k13, true);
M = eye(3); encontrado = false;

% Un cuadrilatero de area > 10000 necesita miles de pixeles: las manchas chicas (figuras o
% huecos) se saltan. No cambia el resultado, solo el tiempo.
MIN_PX = 4000;
[L, nf] = bwlabel(mask, 8);
mp = false(size(mask) + 2); mp(2:end - 1, 2:end - 1) = mask;
[Lf, nh] = bwlabel(~mask, 4);                             % fondo y huecos
borde = false(nh + 1, 1);
borde(Lf(1, :) + 1) = true; borde(Lf(end, :) + 1) = true;
borde(Lf(:, 1) + 1) = true; borde(Lf(:, end) + 1) = true;
% primer pixel (orden de lectura) solo de las regiones grandes: son pocas
[xs, ys, cnt] = primeros_grandes(L, nf, MIN_PX);
[hx, hy, hcnt] = primeros_grandes(Lf, nh, MIN_PX);

% mejores candidatos: el interno mas grande y los dos generales mas grandes.
% Orden: primero los internos (huecos y figuras dentro de un hueco). Las figuras sin padre (p. ej.
% el borde exterior del marco) solo sirven si no hubo ningun interno, asi que se trazan despues y
% solo en ese caso: mismo resultado, un contorno largo menos por frame.
best_int = zeros(4, 2); a_int = -1;
g1 = zeros(4, 2); a_g1 = -1; g2 = zeros(4, 2); a_g2 = -1; n_gen = 0;
total = nf + nh;
for pasada = 1:2
    if pasada == 2 && a_int > 0, break; end
    for k = 1:total
        if k <= nf
            if cnt(k) < MIN_PX, continue; end
            x0 = xs(k); y0 = ys(k);
            tiene_padre = y0 > 1 && Lf(y0 - 1, x0) > 0 && ~borde(Lf(y0 - 1, x0) + 1);
            if tiene_padre ~= (pasada == 1), continue; end
            P = trazar_contorno(mp, x0 + 1, y0 + 1, false, true);
        else
            if pasada == 2, continue; end
            hh = k - nf;
            if hcnt(hh) < MIN_PX || borde(hh + 1), continue; end
            % el borde del hueco empieza en el pixel de la figura a la izquierda de su primer pixel
            P = trazar_contorno(mp, hx(hh), hy(hh) + 1, true, true);
            tiene_padre = true;
        end
        P = [P(:, 1) + desp(1), P(:, 2) + desp(2)];   % de la ventana a la imagen completa
        P = puntos_sin_distorsion(P, K, dist);    % el contorno, a la imagen corregida
        ap = ocv_aprox_poligono(P, 0.05 * ocv_perimetro(P));
        if size(ap, 1) ~= 4, continue; end
        a = ocv_area(ap);
        if a <= 10000, continue; end
        n_gen = n_gen + 1;
        q = ap(1:4, :);                                       % tamano fijo 4x2
        if a > a_g1
            g2 = g1; a_g2 = a_g1; g1 = q; a_g1 = a;
        elseif a > a_g2
            g2 = q; a_g2 = a;
        end
        if tiene_padre && a > a_int, best_int = q; a_int = a; end
    end
end
if a_int > 0
    pts = best_int;
elseif n_gen >= 2
    pts = g2;
elseif n_gen == 1
    pts = g1;
else
    return;
end
suma = pts(:, 1) + pts(:, 2); dif = pts(:, 2) - pts(:, 1);
[~, i0] = min(suma); [~, i2] = max(suma); [~, i1] = min(dif); [~, i3] = max(dif);
src = pts([i0, i1, i2, i3], :);
dst = [0, 0; lado - 1, 0; lado - 1, lado - 1; 0, lado - 1];
M = ocv_transformacion_perspectiva(src, dst);
encontrado = true;
end

function [xs, ys, cuenta] = primeros_grandes(L, n, minimo)
% Cuantos pixeles tiene cada etiqueta y, solo para las que tienen >= minimo, su primer pixel
% en orden de lectura (fila por fila). xs, ys desde 1; 0 en las chicas.
cuenta = accumarray(double(L(L > 0)), 1, [n, 1]);
xs = zeros(n, 1); ys = zeros(n, 1);
for k = 1:n
    if cuenta(k) < minimo, continue; end
    B = L == k;
    fy = find(any(B, 2), 1);
    if isempty(fy), continue; end
    fx = find(B(fy(1), :), 1);
    xs(k) = fx(1); ys(k) = fy(1);                         % (1): escalar para Coder
end
end
