function P = trazar_contorno(m, x0, y0, es_hueco, simple)
% Sigue un borde como cv2.findContours (icvFetchContour, imgproc/src/contours.cpp):
% mismo punto inicial, mismo sentido y mismos puntos.
% m: mascara logica CON un pixel de ceros alrededor. (x0, y0): pixel inicial en m (desde 1):
%   borde externo -> primer pixel de la figura en orden de lectura;
%   borde de hueco -> el pixel de la figura justo a la izquierda del primer pixel del hueco.
% simple = true: solo los puntos donde cambia la direccion (CHAIN_APPROX_SIMPLE).
% P: puntos [x y] en coordenadas de la imagen original de OpenCV (desde 0).
dx = [1, 1, 0, -1, -1, -1, 0, 1];          % codigos de cadena 0..7 (icvCodeDeltas)
dy = [0, -1, -1, -1, 0, 1, 1, 1];
coder.varsize('P', [Inf, 2], [1, 0]);
cap = 1024; P = zeros(cap, 2); n = 0;
if es_hueco, s = 0; else, s = 4; end
s_end = s;
x1 = x0; y1 = y0;
while true
    s = mod(s - 1, 8);
    x1 = x0 + dx(s + 1); y1 = y0 + dy(s + 1);
    if m(y1, x1) || s == s_end, break; end
end
if s == s_end && ~m(y1, x1)                % un solo pixel
    P = [x0 - 2, y0 - 2];
    return;
end
x3 = x0; y3 = y0; px = x0; py = y0;
prev_s = bitxor(s, 4);
while true
    s_end = s;
    x4 = x3; y4 = y3;
    while s < 15
        s = s + 1;
        x4 = x3 + dx(mod(s, 8) + 1); y4 = y3 + dy(mod(s, 8) + 1);
        if m(y4, x4), break; end
    end
    s = mod(s, 8);
    if ~simple || s ~= prev_s
        if n == cap, P = [P; zeros(cap, 2)]; cap = 2 * cap; end %#ok<AGROW>
        n = n + 1; P(n, 1) = px - 2; P(n, 2) = py - 2;
        prev_s = s;
    end
    px = px + dx(s + 1); py = py + dy(s + 1);
    if x4 == x0 && y4 == y0 && x3 == x1 && y3 == y1, break; end
    x3 = x4; y3 = y4;
    s = mod(s + 4, 8);
end
P = P(1:n, :);
end
