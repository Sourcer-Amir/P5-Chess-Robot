function c = nombre_color(rgb)
% Color de una mediana RGB (0-255), igual que vision.nombre_color, como numero:
% 1 negro, 2 blanco, 3 gris, 4 rojo, 5 naranja, 6 amarillo, 7 verde, 8 cian, 9 azul,
% 10 morado, 11 rosa.
hsv = double(ocv_hsv(reshape(uint8(rgb), 1, 1, 3)));
hg = hsv(1) * 2; s = hsv(2) / 255; v = hsv(3) / 255;
if v < 0.20,                 c = 1;
elseif s < 0.15 && v > 0.80, c = 2;
elseif s < 0.15,             c = 3;
elseif hg < 15 || hg >= 345, c = 4;
elseif hg < 33,              c = 5;
elseif hg < 70,              c = 6;
elseif hg < 170,             c = 7;
elseif hg < 190,             c = 8;
elseif hg < 260,             c = 9;
elseif hg < 300,             c = 10;
else,                        c = 11;
end
end
