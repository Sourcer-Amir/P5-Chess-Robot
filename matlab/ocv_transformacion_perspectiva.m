function M = ocv_transformacion_perspectiva(src, dst)
% cv2.getPerspectiveTransform: homografia 3x3 que lleva 4 puntos src a 4 puntos dst (filas [x y]).
A = zeros(8); b = zeros(8, 1);
for i = 1:4
    x = src(i, 1); y = src(i, 2); u = dst(i, 1); v = dst(i, 2);
    A(i, :)     = [x, y, 1, 0, 0, 0, -x * u, -y * u];
    A(i + 4, :) = [0, 0, 0, x, y, 1, -x * v, -y * v];
    b(i) = u; b(i + 4) = v;
end
m = A \ b;
M = [m(1:3)'; m(4:6)'; m(7:8)', 1];
end
