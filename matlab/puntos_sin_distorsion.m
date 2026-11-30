function q = puntos_sin_distorsion(p, K, dist)
% Como cv2.undistortPoints(p, K, dist, P=K): de pixeles de la imagen cruda (con distorsion)
% a pixeles de la imagen corregida. p: N x 2. Iteracion de punto fijo (como OpenCV).
if all(dist == 0), q = p; return; end
xd = (p(:, 1) - K(1, 3)) / K(1, 1); yd = (p(:, 2) - K(2, 3)) / K(2, 2);
x = xd; y = yd;
for it = 1:20
    r2 = x .^ 2 + y .^ 2;
    rad = 1 + dist(1) * r2 + dist(2) * r2 .^ 2 + dist(5) * r2 .^ 3;
    dx = 2 * dist(3) * x .* y + dist(4) * (r2 + 2 * x .^ 2);
    dy = dist(3) * (r2 + 2 * y .^ 2) + 2 * dist(4) * x .* y;
    x = (xd - dx) ./ rad; y = (yd - dy) ./ rad;
end
q = [x * K(1, 1) + K(1, 3), y * K(2, 2) + K(2, 3)];
end
