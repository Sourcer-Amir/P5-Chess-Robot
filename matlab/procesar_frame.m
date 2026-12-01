function out = procesar_frame(rgb, K, cfg)
% Toda la vision de un frame:
%   1. marco verde -> homografia M (buscando primero en la ventana del frame anterior), suavizada
%   2. pose de la camara (altura) y plano rectificado 800x800 a la altura de la base de las piezas
%   3. si el tablero no cambio, se repiten las piezas; si cambio, piezas.analizar
% La imagen NO se corrige completa: el marco se busca en la cruda y solo sus contornos se
% corrigen; el plano rectificado se muestrea directo de la cruda (ocv.warp_perspectiva).
% Entradas
%   rgb : frame RGB uint8 del ojo izquierdo, tal cual sale de la camara.
%   K   : 3x3 de la ZED.   cfg : parametros_pi (lado, lado_marco_mm, altura_cara_mm, verde_bajo,
%   verde_alto, dist, alfa, reiniciar = olvidar ventana, suavizado y reuso, umbrales).
% Salida (struct de tamano fijo, compatible con MATLAB Coder)
%   estado : 0 ok, 1 sin marco, 2 fallo la pose      marco: true si se encontro el marco verde
%   M, plano, altura_mm, y las piezas: n, datos (fila col forma cx cy color), cont_xy, cont_ini,
%   cont_n (contorno de la pieza k = cont_xy(cont_ini(k) : cont_ini(k)+cont_n(k)-1, :)).
persistent esq_prev hay_prev caja hay_caja ref caja_ref hay_ref reusos n_p datos_p xy_p ini_p num_p
MAXP = 32;
coder.varsize('ref', [Inf, Inf, 3], [1, 1, 0]);
coder.varsize('xy_p', [Inf, 2], [1, 0]);
if isempty(hay_prev) || cfg.reiniciar
    esq_prev = zeros(4, 2); hay_prev = false;
    caja = [1, 1, 1, 1]; hay_caja = false;
    ref = zeros(1, 1, 3, 'single'); caja_ref = [1, 1, 1, 1]; hay_ref = false; reusos = 0;
    n_p = 0; datos_p = zeros(MAXP, 6); ini_p = zeros(MAXP, 1); num_p = zeros(MAXP, 1);
    xy_p = zeros(0, 2);
end
lado = cfg.lado;
dist = cfg.dist;
% Ventana: el marco se busca primero solo alrededor de donde estaba en el frame anterior
% (VENTANA = fraccion de la imagen; el marco ocupa ~13 %). Si ahi no aparece, en toda la imagen.
VENTANA = 0.23;
[Himg, Wimg, ~] = size(rgb);
M = eye(3); encontrado = false;
if hay_caja
    x1 = caja(1); y1 = caja(2); x2 = caja(3); y2 = caja(4);
    [M, encontrado] = marco.homografia(rgb(y1:y2, x1:x2, :), lado, cfg.verde_bajo, cfg.verde_alto, ...
                                       K, dist, [x1 - 1, y1 - 1]);
end
if ~encontrado
    [M, encontrado] = marco.homografia(rgb, lado, cfg.verde_bajo, cfg.verde_alto, K, dist, [0, 0]);
end
if encontrado
    % caja del borde interno del marco (esquinas de M) agrandada hasta VENTANA de la imagen,
    % con al menos 60 px de margen (ancho de la cinta verde + el cierre 13x13)
    e = marco.esquinas(M, lado);
    bx1 = min(e(:, 1)); bx2 = max(e(:, 1)); by1 = min(e(:, 2)); by2 = max(e(:, 2));
    s = (bx2 - bx1) + (by2 - by1);
    m = (-s + sqrt(s ^ 2 - 4 * ((bx2 - bx1) * (by2 - by1) - VENTANA * Himg * Wimg))) / 4;
    m = max(m, 60);
    caja = [max(1, floor(bx1 - m)), max(1, floor(by1 - m)), min(Wimg, ceil(bx2 + m)), min(Himg, ceil(by2 + m))];
    hay_caja = true;
else
    hay_caja = false;
end
out = struct('estado', 1, 'marco', encontrado, 'M', M, 'plano', zeros(lado, lado, 3, 'uint8'), ...
             'altura_mm', 0, 'n', 0, 'datos', zeros(MAXP, 6), ...
             'cont_xy', zeros(0, 2), 'cont_ini', zeros(MAXP, 1), 'cont_n', zeros(MAXP, 1));
coder.varsize('out.cont_xy', [Inf, 2], [1, 0]);
if ~encontrado, return; end
% suavizado de las esquinas entre frames (si no saltaron mas de 40 px: el tablero se movio)
esq = marco.esquinas(M, lado);
if hay_prev && max(abs(esq(:) - esq_prev(:))) < 40
    esq = (1 - cfg.alfa) * esq_prev + cfg.alfa * esq;
end
esq_prev = esq; hay_prev = true;
tf = fitgeotform2d(esq, [0, 0; lado - 1, 0; lado - 1, lado - 1; 0, lado - 1], 'projective');
M = tf.A / tf.A(3, 3);
out.M = M;
[R, t, ok] = marco.pose(marco.esquinas(M, lado), cfg.lado_marco_mm, K);
if ~ok, out.estado = 2; return; end
Mh = marco.homografia_a_altura(R, t, K, cfg.lado_marco_mm, cfg.altura_cara_mm, lado);
out.plano = ocv.warp_perspectiva(rgb, Mh, lado, K, dist);
out.altura_mm = marco.centro_camara(R, t);
% Reusar: se compara la imagen CRUDA solo dentro del tablero (caja del borde interno del marco
% del ultimo frame analizado, 10 px hacia adentro), en bloques de 8x8 px, contra la de ese frame
% (no la del anterior: un cambio lento tambien se acumula). La camara esta fija, asi que el temblor
% de la homografia no cuenta, ni las manchas de luz fuera del tablero. Sin cambio = menos de 3
% bloques con diferencia > 40 en algun canal (una pieza tapa ~16 bloques; el ruido de la camara
% mueve un bloque < 5). Maximo 10 repeticiones seguidas.
iguales = false;
if hay_ref && reusos < 10
    peq = bloques8(rgb(caja_ref(2):caja_ref(4), caja_ref(1):caja_ref(3), :));
    if isequal(size(peq), size(ref))
        dif = any(abs(peq - ref) > 40, 3);
        iguales = sum(dif(:)) < 3;
    end
end
if iguales
    reusos = reusos + 1;
    out.n = n_p; out.datos = datos_p; out.cont_xy = xy_p; out.cont_ini = ini_p; out.cont_n = num_p;
else
    [out.n, out.datos, out.cont_xy, out.cont_ini, out.cont_n] = piezas.analizar(out.plano, cfg.umbrales);
    n_p = out.n; datos_p = out.datos; xy_p = out.cont_xy; ini_p = out.cont_ini; num_p = out.cont_n;
    e = marco.esquinas(M, lado);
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
