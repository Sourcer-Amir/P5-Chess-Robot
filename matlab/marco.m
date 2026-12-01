classdef marco
% El marco verde y la camara: homografia del marco, esquinas, pose de la camara, homografia
% a la altura de las piezas y altura de la camara. Uso: marco.homografia(...), marco.pose(...), ...
methods (Static)
    function [M, encontrado] = homografia(rgb, lado, verde_bajo, verde_alto, K, dist, desp)
    % Mascara del marco verde (cierre 13x13), sus huecos y, de los huecos grandes que no tocan la
    % orilla, el cuadrilatero mas grande: el borde INTERNO del marco. Homografia imagen -> plano
    % lado x lado. rgb es la imagen cruda: la mascara se calcula en ella y cada contorno se pasa
    % a la imagen corregida (dist) antes de buscar el cuadrilatero, asi no se corrige la imagen
    % completa. Si el hueco del marco no aparece (marco tapado o abierto) no hay marco: mejor
    % saltar el frame que usar otro cuadrilatero y leer mal el tablero.
    % desp = [dx dy]: si rgb es una ventana recortada de la imagen, su esquina sup-izq (0-based)
    % en la imagen completa; los contornos se pasan a coordenadas completas antes de todo lo demas.
    % encontrado = false si no hay marco (M = eye(3) en ese caso).
    mask = ocv.en_rango(rgb, verde_bajo, verde_alto);
    k13 = true(13);           % MORPH_CLOSE 7x7 con iterations=2 = 13x13 (OpenCV agranda el rectangulo)
    mask = ocv.morf(ocv.morf(mask, k13, false), k13, true);
    M = eye(3); encontrado = false;

    % Un cuadrilatero de area > 10000 necesita miles de pixeles: los huecos chicos se saltan.
    MIN_PX = 4000;
    mp = false(size(mask) + 2); mp(2:end - 1, 2:end - 1) = mask;
    [Lf, nh] = bwlabel(~mask, 4);                             % fondo y huecos
    borde = false(nh + 1, 1);
    borde(Lf(1, :) + 1) = true; borde(Lf(end, :) + 1) = true;
    borde(Lf(:, 1) + 1) = true; borde(Lf(:, end) + 1) = true;
    [hx, hy, hcnt] = marco.primeros_grandes(Lf, nh, MIN_PX);  % primer pixel de los huecos grandes

    pts = zeros(4, 2); a_max = -1;
    for hh = 1:nh
        if hcnt(hh) < MIN_PX || borde(hh + 1), continue; end
        % el borde del hueco empieza en el pixel del marco a la izquierda de su primer pixel
        P = ocv.trazar_contorno(mp, hx(hh), hy(hh) + 1, true, true);
        P = [P(:, 1) + desp(1), P(:, 2) + desp(2)];   % de la ventana a la imagen completa
        P = ocv.sin_distorsion(P, K, dist);           % el contorno, a la imagen corregida
        ap = ocv.aprox_poligono(P, 0.05 * ocv.perimetro(P));
        if size(ap, 1) ~= 4, continue; end
        a = ocv.area(ap);
        if a > 10000 && a > a_max, pts = ap(1:4, :); a_max = a; end   % tamano fijo 4x2
    end
    if a_max < 0, return; end
    suma = pts(:, 1) + pts(:, 2); dif = pts(:, 2) - pts(:, 1);
    [~, i0] = min(suma); [~, i2] = max(suma); [~, i1] = min(dif); [~, i3] = max(dif);
    src = pts([i0, i1, i2, i3], :);
    dst = [0, 0; lado - 1, 0; lado - 1, lado - 1; 0, lado - 1];
    M = ocv.transformacion_perspectiva(src, dst);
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

    function esq = esquinas(M, lado)
    % Las 4 esquinas en la imagen (sup-izq, sup-der, inf-der, inf-izq) a partir de M.
    dst = [0, 0; lado - 1, 0; lado - 1, lado - 1; 0, lado - 1];
    p = (M \ [dst, ones(4, 1)]')';
    esq = p(:, 1:2) ./ p(:, 3);
    end

    function [R, t, ok] = pose(esq, lado_mm, K)
    % Pose de la camara con las 4 esquinas del marco (como cv2.solvePnP con SOLVEPNP_IPPE).
    % esq: 4x2 en px (sup-izq, sup-der, inf-der, inf-izq). Devuelve R (3x3) y t (3x1) del
    % marco del tablero a la camara; ok = false si fallo (como cuando solvePnP falla).
    % Se parte de la homografia y se afina con Gauss-Newton
    % minimizando el error de reproyeccion.
    obj = [0, 0; lado_mm, 0; lado_mm, lado_mm; 0, lado_mm];
    xn = (K \ [esq, ones(4, 1)]')';
    xn = xn(:, 1:2) ./ xn(:, 3);
    Hn = ocv.transformacion_perspectiva(obj, xn);
    lam = 2 / (norm(Hn(:, 1)) + norm(Hn(:, 2)));
    if Hn(3, 3) * lam < 0, lam = -lam; end
    r1 = Hn(:, 1) * lam; r2 = Hn(:, 2) * lam;
    [U, ~, V] = svd([r1, r2, cross(r1, r2)]);
    R = U * diag([1, 1, det(U * V')]) * V';
    t = Hn(:, 3) * lam;
    X = [obj, zeros(4, 1)]';
    for it = 1:20
        [e, J] = marco.residuo(R, t, X, xn);
        d = -(J' * J + 1e-12 * eye(6)) \ (J' * e);
        if any(~isfinite(d)), break; end
        R = R * marco.rodrigues(d(1:3)); t = t + d(4:6);
        if norm(d) < 1e-12, break; end
    end
    ok = all(isfinite(R(:))) && all(isfinite(t)) && t(3) > 0;
    end

    function [e, J] = residuo(R, t, X, xn)
    e = marco.proy(R, t, X, xn); J = zeros(numel(e), 6); h = 1e-7;
    for k = 1:6
        d = zeros(6, 1); d(k) = h;
        J(:, k) = (marco.proy(R * marco.rodrigues(d(1:3)), t + d(4:6), X, xn) - e) / h;
    end
    end

    function e = proy(R, t, X, xn)
    Y = R * X + t;
    p = (Y(1:2, :) ./ Y(3, :))';
    e = reshape(p - xn, [], 1);
    end

    function Rm = rodrigues(w)
    th = norm(w);
    if th < 1e-15, Rm = eye(3); return; end
    k = w / th; Kx = [0, -k(3), k(2); k(3), 0, -k(1); -k(2), k(1), 0];
    Rm = eye(3) + sin(th) * Kx + (1 - cos(th)) * (Kx * Kx);
    end

    function Mh = homografia_a_altura(R, t, K, lado_mm, altura_mm, lado_px)
    % Homografia imagen -> plano rectificado del plano que esta a altura_mm sobre el tablero.
    H = K * [R(:, 1), R(:, 2), R(:, 3) * (-altura_mm) + t(:)];
    s = (lado_px - 1) / lado_mm;
    Mh = diag([s, s, 1]) / H;
    end

    function altura = centro_camara(R, t)
    % Altura de la camara sobre el tablero (mm): su centro optico en coordenadas del tablero.
    C = -R' * t(:);
    altura = -C(3);
    end

end
end
