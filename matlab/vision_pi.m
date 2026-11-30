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
