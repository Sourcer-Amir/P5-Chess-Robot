classdef marco
% Todo lo del marco verde y la cámara: encontrar el marco, sus esquinas, desde dónde lo ve la
% cámara (pose) y a qué altura está.
% Se usa así: marco.homografia(...), marco.pose(...), ...
methods (Static)
    function [M, encontrado] = homografia(rgb, lado, verde_bajo, verde_alto, K, dist, desp)
    % Encuentra el marco verde y calcula M, la matriz que lleva la foto a un tablero visto desde
    % arriba de lado x lado píxeles.
    % La idea: hacemos una máscara de lo verde y buscamos los huecos que deja. El hueco grande
    % del centro es el tablero, y su borde es el borde de adentro del marco. Si ese hueco no
    % aparece (alguien tapa el marco), mejor no regresar nada que leer mal el tablero.
    % Solo corregimos la distorsión del lente a los puntos del borde, no a toda la foto.
    %   desp: si rgb es un recorte de la foto, dónde está su esquina de arriba a la izquierda.
    %   encontrado: false si no se vio el marco (en ese caso M = eye(3)).
    mask = ocv.en_rango(rgb, verde_bajo, verde_alto);
    mask = ocv.cierre(mask, 13);      % tapa los huequitos de la cinta verde
    M = eye(3); encontrado = false;

    % El tablero es un hueco de miles de píxeles; los huecos chicos ni los revisamos.
    MIN_PX = 4000;
    mp = false(size(mask) + 2); mp(2:end - 1, 2:end - 1) = mask;
    [Lf, nh] = bwlabel(~mask, 4);                             % numeramos todo lo que no es verde
    borde = false(nh + 1, 1);
    borde(Lf(1, :) + 1) = true; borde(Lf(end, :) + 1) = true;     % lo que toca la orilla es fondo
    borde(Lf(:, 1) + 1) = true; borde(Lf(:, end) + 1) = true;
    [hx, hy, hcnt] = marco.primeros_grandes(Lf, nh, MIN_PX);  % dónde empieza cada hueco grande

    pts = zeros(4, 2); a_max = -1;
    for hh = 1:nh
        if hcnt(hh) < MIN_PX || borde(hh + 1), continue; end
        % Trazamos el borde del hueco y nos quedamos con el cuadrilátero más grande.
        P = ocv.trazar_contorno(mp, hx(hh), hy(hh) + 1, true, true);
        P = [P(:, 1) + desp(1), P(:, 2) + desp(2)];   % del recorte a la foto completa
        P = ocv.sin_distorsion(P, K, dist);           % sin la distorsión del lente
        ap = ocv.aprox_poligono(P, 0.05 * ocv.perimetro(P));
        if size(ap, 1) ~= 4, continue; end
        a = polyarea(ap(:, 1), ap(:, 2));
        if a > 10000 && a > a_max, pts = ap(1:4, :); a_max = a; end   % el más grande hasta ahora
    end
    if a_max < 0, return; end
    % Ordenamos las esquinas: arriba-izq, arriba-der, abajo-der, abajo-izq.
    suma = pts(:, 1) + pts(:, 2); dif = pts(:, 2) - pts(:, 1);
    [~, i0] = min(suma); [~, i2] = max(suma); [~, i1] = min(dif); [~, i3] = max(dif);
    src = pts([i0, i1, i2, i3], :);
    dst = [0, 0; lado - 1, 0; lado - 1, lado - 1; 0, lado - 1];
    tf = fitgeotform2d(src, dst, 'projective'); M = tf.A / tf.A(3, 3);
    encontrado = true;
    end

    function [xs, ys, cuenta] = primeros_grandes(L, n, minimo)
    % Cuántos píxeles tiene cada hueco y, solo para los grandes, su primer píxel leyendo fila
    % por fila. A los chicos les deja 0.
    cuenta = accumarray(double(L(L > 0)), 1, [n, 1]);
    xs = zeros(n, 1); ys = zeros(n, 1);
    for k = 1:n
        if cuenta(k) < minimo, continue; end
        B = L == k;
        fy = find(any(B, 2), 1);
        if isempty(fy), continue; end
        fx = find(B(fy(1), :), 1);
        xs(k) = fx(1); ys(k) = fy(1);                         % el (1) es para que Coder sepa que es un solo número
    end
    end

    function esq = esquinas(M, lado)
    % Dónde quedan en la foto las 4 esquinas del tablero (arriba-izq, arriba-der, abajo-der,
    % abajo-izq), usando M al revés.
    dst = [0, 0; lado - 1, 0; lado - 1, lado - 1; 0, lado - 1];
    p = (M \ [dst, ones(4, 1)]')';
    esq = p(:, 1:2) ./ p(:, 3);
    end

    function [R, t, ok] = pose(esq, lado_mm, K)
    % Desde dónde y con qué ángulo ve la cámara al tablero, sabiendo que el marco es un
    % cuadrado de lado_mm y dónde salen sus 4 esquinas en la foto (lo mismo que solvePnP).
    % Primero sacamos una estimación con la homografía y luego la afinamos (Gauss-Newton)
    % hasta que las esquinas proyectadas caigan justo donde se ven en la foto.
    %   R, t: giro y posición del tablero respecto a la cámara. ok = false si no se pudo.
    obj = [0, 0; lado_mm, 0; lado_mm, lado_mm; 0, lado_mm];        % el marco real, en mm
    xn = (K \ [esq, ones(4, 1)]')';
    xn = xn(:, 1:2) ./ xn(:, 3);
    tf = fitgeotform2d(obj, xn, 'projective'); Hn = tf.A / tf.A(3, 3);
    lam = 2 / (norm(Hn(:, 1)) + norm(Hn(:, 2)));
    if Hn(3, 3) * lam < 0, lam = -lam; end
    r1 = Hn(:, 1) * lam; r2 = Hn(:, 2) * lam;          % las dos primeras columnas del giro
    [U, ~, V] = svd([r1, r2, cross(r1, r2)]);          % la rotación válida más parecida
    R = U * diag([1, 1, det(U * V')]) * V';
    t = Hn(:, 3) * lam;
    X = [obj, zeros(4, 1)]';
    for it = 1:20                                      % afinamos (máximo 20 pasos)
        [e, J] = marco.residuo(R, t, X, xn);
        d = -(J' * J + 1e-12 * eye(6)) \ (J' * e);
        if any(~isfinite(d)), break; end
        R = R * marco.rodrigues(d(1:3)); t = t + d(4:6);
        if norm(d) < 1e-12, break; end
    end
    ok = all(isfinite(R(:))) && all(isfinite(t)) && t(3) > 0;
    end

    function [e, J] = residuo(R, t, X, xn)
    % Qué tan lejos caen las esquinas proyectadas (e) y cómo cambia eso si movemos un poco el
    % giro o la posición (J, calculado con diferencias pequeñitas).
    e = marco.proy(R, t, X, xn); J = zeros(numel(e), 6); h = 1e-7;
    for k = 1:6
        d = zeros(6, 1); d(k) = h;
        J(:, k) = (marco.proy(R * marco.rodrigues(d(1:3)), t + d(4:6), X, xn) - e) / h;
    end
    end

    function e = proy(R, t, X, xn)
    % Proyecta las esquinas del marco con R y t y regresa la diferencia con las que se ven.
    Y = R * X + t;
    p = (Y(1:2, :) ./ Y(3, :))';
    e = reshape(p - xn, [], 1);
    end

    function Rm = rodrigues(w)
    % Convierte un giro chiquito (eje por ángulo) en una matriz de rotación.
    th = norm(w);
    if th < 1e-15, Rm = eye(3); return; end
    k = w / th; Kx = [0, -k(3), k(2); k(3), 0, -k(1); -k(2), k(1), 0];
    Rm = eye(3) + sin(th) * Kx + (1 - cos(th)) * (Kx * Kx);
    end

    function Mh = homografia_a_altura(R, t, K, lado_mm, altura_mm, lado_px)
    % Como M, pero para un plano que está altura_mm arriba del tablero: así enderezamos la
    % imagen a la altura de la cara de las piezas y no a la del tablero.
    H = K * [R(:, 1), R(:, 2), R(:, 3) * (-altura_mm) + t(:)];
    s = (lado_px - 1) / lado_mm;
    Mh = diag([s, s, 1]) / H;
    end

    function altura = centro_camara(R, t)
    % A cuántos mm sobre el tablero está la cámara.
    C = -R' * t(:);
    altura = -C(3);
    end

end
end
