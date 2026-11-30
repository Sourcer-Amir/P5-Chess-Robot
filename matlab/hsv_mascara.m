function m = hsv_mascara(rgb, bajos, altos)
% Igual que  cv2.inRange(cvtColor(img, RGB2HSV), bajo1, alto1) | ... | (bajoN, altoN),
% pero mas rapido. Mismas tablas enteras que ocv_hsv (resultado identico bit a bit).
% bajos, altos: N x 3 (H 0-179, S y V 0-255).
% 1. Descarte barato en enteros sobre toda la imagen (deja pasar de mas, nunca de menos):
%    - brillo V dentro del rango;
%    - saturacion aproximada: S >= Smin exige 255*d >= (Smin - 1)*v (el redondeo de la tabla
%      de OpenCV mueve S menos de 0.53);
%    - canal maximo compatible con el rango de tono: R max -> H en [0,30] o [150,179],
%      G max -> [30,90], B max -> [90,150] (con 1 de holgura). Asi las casillas negras
%      azuladas (B max) ni se miran al buscar naranja, y al buscar verde solo pasa G max.
% 2. S y H exactos (como antes) solo en los que pasaron.
r = rgb(:, :, 1); g = rgb(:, :, 2); b = rgb(:, :, 3);
v = max(max(r, g), b);
d = v - min(min(r, g), b);                       % uint8, nunca negativo
d255 = uint16(d) * 255; v16 = uint16(v);
esR = r == v; esG = g == v; esB = b == v;
cand = false(size(v));
for k = 1:size(bajos, 1)
    lo = bajos(k, 1); hi = altos(k, 1);
    okR = (lo <= 31 && hi >= 0) || hi >= 149;    % el rango de tono toca el sector de R max
    okG = lo <= 91 && hi >= 29;
    okB = lo <= 151 && hi >= 89;
    sec = false(size(v));
    if okR, sec = sec | esR; end
    if okG, sec = sec | esG; end
    if okB, sec = sec | esB; end
    cand = cand | (sec & v >= bajos(k, 3) & v <= altos(k, 3) & ...
                   d255 >= uint16(max(bajos(k, 2) - 1, 0)) * v16);
end
idx = find(cand);
vi = double(v(idx)); di = double(d(idx));
i = 1:255;
sdiv = [0, round(255 * 4096 ./ i)];
hdiv = [0, round(180 * 4096 ./ (6 * i))];
s = floor((di .* sdiv(vi + 1)' + 2048) / 4096);
okS = false(size(idx));
for k = 1:size(bajos, 1)
    okS = okS | (s >= bajos(k, 2) & s <= altos(k, 2) & vi >= bajos(k, 3) & vi <= altos(k, 3));
end
idx = idx(okS); vi = vi(okS); di = di(okS); s = s(okS);
ri = double(r(idx)); gi = double(g(idx)); bi = double(b(idx));
h = ri - gi + 4 * di;
eg = vi == gi; h(eg) = bi(eg) - ri(eg) + 2 * di(eg);
er = vi == ri; h(er) = gi(er) - bi(er);
h = floor((h .* hdiv(di + 1)' + 2048) / 4096);
h(h < 0) = h(h < 0) + 180;
ok = false(size(idx));
for k = 1:size(bajos, 1)
    ok = ok | (h >= bajos(k, 1) & h <= altos(k, 1) & s >= bajos(k, 2) & s <= altos(k, 2) & ...
               vi >= bajos(k, 3) & vi <= altos(k, 3));
end
m = false(size(v));
m(idx(ok)) = true;
end
