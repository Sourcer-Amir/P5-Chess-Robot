function vision_pi() %#codegen
% p5: programa que se compila y corre en la Raspberry Pi (sin MATLAB en la Pi).
%   - captura la ZED, hace toda la vision (procesar_frame) y decide la pieza de cada casilla;
%   - manda a Python UNA linea por frame por la salida estandar:
%         S estado altura_mm c1 c2 ... c64
%     estado: 0 ok, 1 sin marco, 2 fallo la pose. c = simbolo de la casilla (fila 0..7, columna
%     0..7 del plano rectificado, por filas): KQRBNP blancas (azul), kqrbnp negras, '.' vacia.
%   - muestra en la pantalla de la Pi lo que procesa (dibujar_vista + displayImage).
% Uso en la Pi:  ./correr.sh   (= vision_pi.elf | python3 main.py)
% Parametros (K, distorsion, colores, umbrales): parametros_pi.m (fijo, copiado de p4).
coder.cinclude('<stdio.h>');           % fflush (fuera de cualquier if: Coder lo exige)
[K, cfg, cam_indice, cam_resolucion] = parametros_pi();
r = raspi();
w = webcam(r, cam_indice, cam_resolucion);   % la ZED: los dos ojos lado a lado
cfg.reiniciar = true;
fps = 0;
while true
    t0 = tic;
    img = snapshot(w);
    ancho = size(img, 2) / 2;
    izq = img(:, 1:ancho, :);                % ojo izquierdo
    out = procesar_frame(izq, K, cfg);
    cfg.reiniciar = false;
    s = tablero_simbolos(out);
    fprintf('S %d %.1f', int32(out.estado), out.altura_mm);
    for k = 1:64
        fprintf(' %c', s(k));
    end
    fprintf('\n');
    if ~coder.target('MATLAB')
        coder.ceval('fflush', coder.opaque('FILE *', 'stdout'));   % que Python la reciba ya
    end
    displayImage(r, dibujar_vista(izq, out, s, fps), 'Title', 'Vision (MATLAB)');
    dt = toc(t0);
    if dt > 0, fps = 0.7 * fps + 0.3 / dt; end
end
end

function s = tablero_simbolos(out)
% Las 64 casillas como texto (fila 0..7 del plano, columna 0..7, por filas): '.' vacia,
% o el simbolo de la pieza (simbolo_pieza). Sin marco o sin pose: todo '.'.
s = repmat('.', 1, 64);
if out.estado ~= 0, return; end
for k = 1:out.n
    f = out.datos(k, 1); c = out.datos(k, 2);
    if f >= 0 && f <= 7 && c >= 0 && c <= 7
        s(f * 8 + c + 1) = simbolo_pieza(out.datos(k, 3), out.datos(k, 13));
    end
end
end

function c = simbolo_pieza(forma, color)
% Forma -> pieza y color -> bando (igual que vision.PIEZA_POR_FORMA y BANDO_POR_COLOR de p4):
%   1 cruz = Rey (K) | 2 triangulo = Alfil (B) | 3 cuadrado = Peon (P)
%   4 circulo = Caballo (N) | 5 pentagono = Dama (Q) | 6 y = Torre (R)
% color 9 (azul) = blancas (mayuscula); 4, 5, 6 (rojo, naranja, amarillo) = negras (minuscula).
letras = 'KBPNQR';
if forma < 1 || forma > 6
    c = '*';
    return;
end
c = letras(forma);
if color ~= 9
    c = char(c + 32);                  % minuscula
end
end
