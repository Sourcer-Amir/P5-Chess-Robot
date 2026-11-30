function hsv = ocv_hsv(rgb)
% Igual que cv2.cvtColor(img, cv2.COLOR_RGB2HSV) para uint8 (H 0-179, S y V 0-255).
% Traduccion de las tablas enteras de OpenCV (imgproc/src/color_hsv.simd.hpp), para que
% los umbrales HSV de config.py sirvan sin cambios.
r = int32(rgb(:,:,1)); g = int32(rgb(:,:,2)); b = int32(rgb(:,:,3));
v = max(max(r, g), b);
d = v - min(min(r, g), b);
i = 1:255;
sdiv = [0, round(255 * 4096 ./ i)];          % sdiv_table
hdiv = [0, round(180 * 4096 ./ (6 * i))];    % hdiv_table180
s = floor((double(d) .* sdiv(double(v) + 1) + 2048) / 4096);
h = double(r - g + 4 * d);                   % caso: maximo en azul
eg = (v == g);  h(eg) = double(b(eg) - r(eg) + 2 * d(eg));
er = (v == r);  h(er) = double(g(er) - b(er));
h = floor((h .* hdiv(double(d) + 1) + 2048) / 4096);
h(h < 0) = h(h < 0) + 180;
hsv = uint8(cat(3, h, s, double(v)));
end
