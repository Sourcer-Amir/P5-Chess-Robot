function out = procesar_frame(rgb, K, cfg)
% Toda la vision de un frame (lo que hacia Juego._procesar con OpenCV):
%   0. la distorsion del lente (cfg.dist) se toma en cuenta sin corregir la imagen completa
%   1. marco verde -> homografia M (suavizada si cfg.suavizar)
%   2. pose de la camara y plano rectificado a la altura de las caras (si hay K)
%   3. piezas: forma y casilla
% Entradas
%   rgb : frame RGB uint8 del ojo izquierdo, tal cual sale de la camara.
%   K   : 3x3; ceros(3) si no hay calibracion.
%   cfg : struct con lado, lado_marco_mm, altura_cara_mm, verde_bajo (1x3), verde_alto (1x3),
%         azul_dif (piezas azules: 0 = umbral segun la luz, > 0 = umbral fijo de B - max(R,G)),
%         dist (1x5: k1 k2 p1 p2 k3; ceros = no corregir), suavizar, alfa, reiniciar
%         (true = olvidar el suavizado), solo_marco (true = parar despues del paso 1),
%         reusar (true = si el tablero no cambio, repetir las piezas del frame anterior),
%         umbrales (struct de vision.UMBRALES).
% Salida (struct de tamano fijo, compatible con MATLAB Coder)
%   estado : 0 ok, 1 sin marco (o solo_marco), 2 fallo la pose
%   mask   : mascara verde; si se busco en la ventana, SOLO la ventana (ver ventana)
%   ventana: [x1 y1 x2 y2] (1-based) donde se busco el marco; ceros = imagen completa
%   reusado: true si las piezas se repitieron del ultimo frame analizado (tablero sin cambios)
%   marco  : true si se encontro el marco verde
%   M, mask, plano, altura_mm, nadir_px, y las piezas: n, datos, cont_xy, cont_ini, cont_n
%   (ver analizar_piezas).
persistent esq_prev hay_prev caja hay_caja ref caja_ref hay_ref reusos n_p datos_p xy_p ini_p num_p
MAXP = 32;
coder.varsize('ref', [Inf, Inf, 3], [1, 1, 0]);
coder.varsize('xy_p', [Inf, 2], [1, 0]);
if isempty(hay_prev) || cfg.reiniciar
    esq_prev = zeros(4, 2); hay_prev = false;
    caja = [1, 1, 1, 1]; hay_caja = false;
    ref = zeros(1, 1, 3, 'single'); caja_ref = [1, 1, 1, 1]; hay_ref = false; reusos = 0;
    n_p = 0; datos_p = zeros(MAXP, 13); ini_p = zeros(MAXP, 1); num_p = zeros(MAXP, 1);
    xy_p = zeros(0, 2);
end
lado = cfg.lado;
hayK = K(3, 3) ~= 0;
dist = cfg.dist;
if ~hayK, dist = zeros(1, 5); end
% La imagen NO se corrige completa: el marco se busca en la cruda y solo sus esquinas se
% corrigen; el plano rectificado se muestrea directo de la cruda (ocv_warp_perspectiva).
% Ventana: el marco se busca primero solo alrededor de donde estaba en el frame anterior
% (VENTANA = fraccion de la imagen; el marco ocupa ~13 %). Si ahi no aparece, en toda la imagen.
VENTANA = 0.23;
[Himg, Wimg, ~] = size(rgb);
M = eye(3); encontrado = false; mask = false(Himg, Wimg);
coder.varsize('mask', [Inf, Inf], [1, 1]);
ventana = [0, 0, 0, 0];
if hay_caja
    x1 = caja(1); y1 = caja(2); x2 = caja(3); y2 = caja(4);
    [M, encontrado, mv] = homografia_verde(rgb(y1:y2, x1:x2, :), lado, cfg.verde_bajo, cfg.verde_alto, ...
                                           K, dist, [x1 - 1, y1 - 1]);
    if encontrado
        mask = mv; ventana = [x1, y1, x2, y2];   % solo la ventana (menos datos de regreso)
    end
end
if ~encontrado
    [M, encontrado, mask] = homografia_verde(rgb, lado, cfg.verde_bajo, cfg.verde_alto, K, dist, [0, 0]);
end
if encontrado
    % caja del borde interno del marco (esquinas de M) agrandada hasta VENTANA de la imagen,
    % con al menos 60 px de margen (ancho de la cinta verde + el cierre 13x13)
    e = esquinas_desde_homografia(M, lado);
    bx1 = min(e(:, 1)); bx2 = max(e(:, 1)); by1 = min(e(:, 2)); by2 = max(e(:, 2));
    s = (bx2 - bx1) + (by2 - by1);
    m = (-s + sqrt(s ^ 2 - 4 * ((bx2 - bx1) * (by2 - by1) - VENTANA * Himg * Wimg))) / 4;
    m = max(m, 60);
    caja = [max(1, floor(bx1 - m)), max(1, floor(by1 - m)), min(Wimg, ceil(bx2 + m)), min(Himg, ceil(by2 + m))];
    hay_caja = true;
else
    hay_caja = false;
end
out = struct('estado', 1, 'marco', encontrado, 'M', M, 'mask', mask, 'plano', zeros(lado, lado, 3, 'uint8'), ...
             'altura_mm', 0, 'nadir_px', [0, 0], 'n', 0, 'datos', zeros(MAXP, 13), ...
             'cont_xy', zeros(0, 2), 'cont_ini', zeros(MAXP, 1), 'cont_n', zeros(MAXP, 1), 'reusado', false, ...
             'ventana', ventana);
coder.varsize('out.mask', [Inf, Inf], [1, 1]);
coder.varsize('out.cont_xy', [Inf, 2], [1, 0]);
if ~encontrado || cfg.solo_marco, return; end
if cfg.suavizar
    esq = esquinas_desde_homografia(M, lado);
    if hay_prev && max(abs(esq(:) - esq_prev(:))) < 40
        esq = (1 - cfg.alfa) * esq_prev + cfg.alfa * esq;
    end
    esq_prev = esq; hay_prev = true;
    M = ocv_transformacion_perspectiva(esq, [0, 0; lado - 1, 0; lado - 1, lado - 1; 0, lado - 1]);
    out.M = M;
end
if hayK && cfg.lado_marco_mm > 0 && cfg.altura_cara_mm > 0
    [R, t, ok] = pose_camara(esquinas_desde_homografia(M, lado), cfg.lado_marco_mm, K);
    if ~ok, out.estado = 2; return; end
    Mh = homografia_a_altura(R, t, K, cfg.lado_marco_mm, cfg.altura_cara_mm, lado);
    out.plano = ocv_warp_perspectiva(rgb, Mh, lado, K, dist);
    [out.nadir_px, out.altura_mm] = centro_camara(R, t, cfg.lado_marco_mm, lado);
else
    out.plano = ocv_warp_perspectiva(rgb, M, lado, K, dist);
end
% Reusar: se compara la imagen CRUDA solo dentro del tablero (caja del borde interno del marco
% del ultimo frame analizado, 10 px hacia adentro), en bloques de 8x8 px, contra la de ese frame
% (no la del anterior: un cambio lento tambien se acumula). La camara esta fija, asi que el temblor
% de la homografia no cuenta, ni las manchas de luz fuera del tablero. Sin cambio = menos de 3
% bloques con diferencia > 40 en algun canal (una pieza tapa ~16 bloques; el ruido de la camara
% mueve un bloque < 5). Maximo 10 repeticiones seguidas.
iguales = false;
if cfg.reusar && hay_ref && reusos < 10
    peq = bloques8(rgb(caja_ref(2):caja_ref(4), caja_ref(1):caja_ref(3), :));
    if isequal(size(peq), size(ref))
        dif = any(abs(peq - ref) > 40, 3);
        iguales = sum(dif(:)) < 3;
    end
end
if iguales
    reusos = reusos + 1;
    out.n = n_p; out.datos = datos_p; out.cont_xy = xy_p; out.cont_ini = ini_p; out.cont_n = num_p;
    out.reusado = true;
else
    [out.n, out.datos, out.cont_xy, out.cont_ini, out.cont_n] = analizar_piezas(out.plano, cfg.umbrales, cfg.azul_dif);
    n_p = out.n; datos_p = out.datos; xy_p = out.cont_xy; ini_p = out.cont_ini; num_p = out.cont_n;
    e = esquinas_desde_homografia(M, lado);
    caja_ref = [max(1, ceil(min(e(:, 1)) + 10)), max(1, ceil(min(e(:, 2)) + 10)), ...
                min(Wimg, floor(max(e(:, 1)) - 10)), min(Himg, floor(max(e(:, 2)) - 10))];
    hay_ref = caja_ref(3) - caja_ref(1) >= 16 && caja_ref(4) - caja_ref(2) >= 16;
    if hay_ref
        ref = bloques8(rgb(caja_ref(2):caja_ref(4), caja_ref(1):caja_ref(3), :));
    end
    reusos = 0;
end
out.estado = 0;
end

function q = bloques8(im)
% Promedio de cada bloque de 8x8 px por canal (single): una version chica de la imagen.
nf = floor(size(im, 1) / 8); nc = floor(size(im, 2) / 8);
s = reshape(single(im(1:nf * 8, 1:nc * 8, :)), 8, nf, 8, nc, 3);
q = reshape(sum(sum(s, 1), 3), nf, nc, 3) / 64;
end
