function out = procesar_frame(rgb, K, cfg)
% Toda la visión de una foto, en tres pasos:
%   1. Encontrar el marco verde (primero cerca de donde estaba en la foto anterior).
%   2. Calcular desde dónde lo ve la cámara y enderezar el tablero a 800x800, visto desde arriba.
%   3. Si el tablero no cambió, repetir las piezas de antes; si cambió, analizarlas otra vez.
% Entradas:
%   rgb: la foto del ojo izquierdo de la ZED, tal cual.   K: los datos del lente.
%   cfg: los parámetros de parametros_pi. Con cfg.reiniciar = true se olvida todo lo anterior.
% Salida:
%   estado: 0 bien, 1 no se ve el marco, 2 no se pudo calcular la pose.
%   También el tablero enderezado (plano), la altura de la cámara y las piezas
%   (n, datos y sus contornos, igual que piezas.analizar).
% Lo que recordamos de una foto a la siguiente.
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
% Para ir más rápido buscamos el marco solo en un recorte alrededor de donde estaba antes
% (el 23 % de la foto; el marco ocupa ~13 %). Si ahí no aparece, lo buscamos en toda la foto.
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
    % El recorte para la siguiente foto: el tablero más un margen igual por los 4 lados, para
    % que sume el 23 % de la foto (y nunca menos de 60 px, para que quepa la cinta verde).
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
% La salida siempre tiene la misma forma (MATLAB Coder lo necesita); empieza como "sin marco".
out = struct('estado', 1, 'marco', encontrado, 'M', M, 'plano', zeros(lado, lado, 3, 'uint8'), ...
             'altura_mm', 0, 'n', 0, 'datos', zeros(MAXP, 6), ...
             'cont_xy', zeros(0, 2), 'cont_ini', zeros(MAXP, 1), 'cont_n', zeros(MAXP, 1));
coder.varsize('out.cont_xy', [Inf, 2], [1, 0]);
if ~encontrado, return; end
% Suavizamos las esquinas para que no tiemblen de una foto a otra. Si saltaron más de 40 px es
% que movieron el tablero, y ahí sí usamos las nuevas tal cual.
esq = marco.esquinas(M, lado);
if hay_prev && max(abs(esq(:) - esq_prev(:))) < 40
    esq = (1 - cfg.alfa) * esq_prev + cfg.alfa * esq;
end
esq_prev = esq; hay_prev = true;
tf = fitgeotform2d(esq, [0, 0; lado - 1, 0; lado - 1, lado - 1; 0, lado - 1], 'projective');
M = tf.A / tf.A(3, 3);
out.M = M;
% La pose de la cámara, el tablero enderezado y la altura.
[R, t, ok] = marco.pose(marco.esquinas(M, lado), cfg.lado_marco_mm, K);
if ~ok, out.estado = 2; return; end
Mh = marco.homografia_a_altura(R, t, K, cfg.lado_marco_mm, cfg.altura_cara_mm, lado);
out.plano = ocv.warp_perspectiva(rgb, Mh, lado, K, dist);
out.altura_mm = marco.centro_camara(R, t);
% ¿Cambió algo en el tablero? Comparamos solo la parte de adentro del tablero contra la última
% foto que sí analizamos, en cuadritos de 8x8 px. Si menos de 3 cuadritos cambiaron mucho (una
% pieza ocupa unos 16), no hubo cambio y repetimos las piezas de antes. Afuera del tablero no
% miramos porque ahí la luz cambia todo el tiempo. Cada 10 repeticiones analizamos de todos modos.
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
% Una versión chiquita de la imagen: el promedio de cada cuadrito de 8x8 píxeles.
nf = floor(size(im, 1) / 8); nc = floor(size(im, 2) / 8);
s = reshape(single(im(1:nf * 8, 1:nc * 8, :)), 8, nf, 8, nc, 3);
q = reshape(sum(sum(s, 1), 3), nf, nc, 3) / 64;
end
