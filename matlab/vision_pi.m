function vision_pi() %#codegen
% El programa principal de la visión. Se compila a C y corre solo en la Raspberry Pi, sin MATLAB.
% En cada vuelta:
%   1. Toma una foto con la ZED y se queda con el ojo izquierdo.
%   2. Hace toda la visión (procesar_frame) y decide qué pieza hay en cada casilla.
%   3. Le manda a Python una línea de texto:  S estado altura c1 c2 ... c64
%      estado: 0 bien, 1 no ve el marco, 2 no pudo calcular la pose.
%      c: lo que hay en cada casilla, fila por fila: KQRBNP blancas (azules), kqrbnp negras
%      (naranjas) y '.' si está vacía.
%   4. Muestra en la pantalla de la Pi lo que está viendo.
% En la Pi se arranca con ./correr.sh, que hace:  vision_pi.elf | python3 main.py
coder.cinclude('<stdio.h>');           % para poder usar fflush de C (Coder lo pide aquí arriba)
[K, cfg, cam_indice, cam_resolucion] = parametros_pi();
r = raspi();
w = webcam(r, cam_indice, cam_resolucion);   % la ZED manda los dos ojos lado a lado
cfg.reiniciar = true;
fps = 0;
while true
    t0 = tic;
    img = snapshot(w);
    ancho = size(img, 2) / 2;
    izq = img(:, 1:ancho, :);                % nos quedamos con la mitad izquierda
    out = procesar_frame(izq, K, cfg);
    cfg.reiniciar = false;
    s = tablero_simbolos(out);
    % La línea para Python.
    fprintf('S %d %.1f', int32(out.estado), out.altura_mm);
    for k = 1:64
        fprintf(' %c', s(k));
    end
    fprintf('\n');
    if ~coder.target('MATLAB')
        coder.ceval('fflush', coder.opaque('FILE *', 'stdout'));   % que salga ya, sin esperar a que se llene el búfer
    end
    displayImage(r, dibujar_vista(izq, out, s, fps), 'Title', 'Vision (MATLAB)');
    dt = toc(t0);                            % fps suavizados para mostrarlos
    if dt > 0, fps = 0.7 * fps + 0.3 / dt; end
end
end

function s = tablero_simbolos(out)
% Arma el texto de las 64 casillas, fila por fila: '.' si está vacía o la letra de la pieza.
% Si no se vio el marco, todo va vacío.
s = repmat('.', 1, 64);
if out.estado ~= 0, return; end
for k = 1:out.n
    f = out.datos(k, 1); c = out.datos(k, 2);
    if f >= 0 && f <= 7 && c >= 0 && c <= 7
        s(f * 8 + c + 1) = simbolo_pieza(out.datos(k, 3), out.datos(k, 6));
    end
end
end

function c = simbolo_pieza(forma, color)
% La figura dice qué pieza es y el color de qué bando:
%   cruz = Rey (K), triángulo = Alfil (B), cuadrado = Peón (P),
%   círculo = Caballo (N), pentágono = Dama (Q), Y = Torre (R).
%   Azul = blancas (mayúscula); naranja = negras (minúscula).
letras = 'KBPNQR';                     % en el orden de las formas: 1 cruz ... 6 Y
c = letras(forma);
if color ~= 9
    c = char(c + 32);                  % a minúscula
end
end
