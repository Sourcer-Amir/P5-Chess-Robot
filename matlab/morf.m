function m = morf(m, se, erosionar)
% Dilatacion (erosionar = false) o erosion (true) binaria, como cv2.dilate / cv2.erode
% (ancla al centro). Fuera de la imagen: 0 al dilatar, 1 al erosionar (igual que OpenCV).
% Elemento rectangular lleno: por filas y columnas con sumas acumuladas (4 pasadas).
[kh, kw] = size(se);
if all(se(:))
    m = caja_columnas(caja_filas(m, kh, erosionar), kw, erosionar);
    return;
end
ay = floor(kh / 2); ax = floor(kw / 2);
[H, W] = size(m);
P = false(H + kh - 1, W + kw - 1);
if erosionar, P(:) = true; end
P(ay + 1:ay + H, ax + 1:ax + W) = m;
out = false(H, W);
if erosionar, out(:) = true; end
for dy = 1:kh
    for dx = 1:kw
        if ~se(dy, dx), continue; end
        if erosionar
            out = out & P(dy:dy + H - 1, dx:dx + W - 1);
        else
            out = out | P(kh - dy + 1:kh - dy + H, kw - dx + 1:kw - dx + W);
        end
    end
end
m = out;
end

function out = caja_filas(m, k, erosionar)
% Ventana vertical de largo k (ancla floor(k/2)), con sumas acumuladas.
a = floor(k / 2);
[H, W] = size(m);
P = false(H + k - 1, W);
if erosionar, P(:) = true; end
P(a + 1:a + H, :) = m;
c = [zeros(1, W, 'single'); cumsum(single(P), 1)];
n = c(k + 1:k + H, :) - c(1:H, :);                  % pixeles encendidos en la ventana
if erosionar, out = n == k; else, out = n > 0; end
end

function out = caja_columnas(m, k, erosionar)
% Ventana horizontal de largo k (ancla floor(k/2)), con sumas acumuladas.
a = floor(k / 2);
[H, W] = size(m);
P = false(H, W + k - 1);
if erosionar, P(:) = true; end
P(:, a + 1:a + W) = m;
c = [zeros(H, 1, 'single'), cumsum(single(P), 2)];
n = c(:, k + 1:k + W) - c(:, 1:W);
if erosionar, out = n == k; else, out = n > 0; end
end
