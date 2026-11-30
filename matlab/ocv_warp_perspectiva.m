function out = ocv_warp_perspectiva(img, M, lado, K, dist)
% cv2.warpPerspective(img, M, (lado, lado)) con interpolacion bilineal y borde negro.
% Si se dan K y dist, img es la imagen CRUDA (con distorsion) y M esta en coordenadas de la
% imagen corregida: cada pixel se busca directo en la cruda (= cv2.remap + warpPerspective,
% pero con una sola interpolacion y sin corregir la imagen completa).
Mi = inv(M);
[u, v] = meshgrid(0:lado - 1, 0:lado - 1);
W = Mi(3,1) * u + Mi(3,2) * v + Mi(3,3);
x = (Mi(1,1) * u + Mi(1,2) * v + Mi(1,3)) ./ W;
y = (Mi(2,1) * u + Mi(2,2) * v + Mi(2,3)) ./ W;
if nargin >= 5 && any(dist ~= 0)
    xn = (x - K(1, 3)) / K(1, 1); yn = (y - K(2, 3)) / K(2, 2);
    r2 = xn .^ 2 + yn .^ 2;
    rad = 1 + dist(1) * r2 + dist(2) * r2 .^ 2 + dist(5) * r2 .^ 3;
    xd = xn .* rad + 2 * dist(3) * xn .* yn + dist(4) * (r2 + 2 * xn .^ 2);
    yd = yn .* rad + dist(3) * (r2 + 2 * yn .^ 2) + 2 * dist(4) * xn .* yn;
    x = K(1, 1) * xd + K(1, 3); y = K(2, 2) * yd + K(2, 3);
end
x = single(x + 1); y = single(y + 1);                  % +1: indices de MATLAB
out = zeros(lado, lado, size(img, 3), 'uint8');
for c = 1:size(img, 3)
    out(:, :, c) = uint8(interp2(single(img(:, :, c)), x, y, 'linear', 0));
end
end
