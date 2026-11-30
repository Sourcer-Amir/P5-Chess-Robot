function prof = ocv_defectos(P, idx)
% Profundidad (px) de cada defecto de convexidad, como cv2.convexityDefects (columna 3 / 256).
% Para cada arista de la envolvente, el punto del contorno mas alejado de ella entre sus
% dos vertices (imgproc/src/convhull.cpp). Solo se devuelven los defectos con profundidad > 0.
n = size(P, 1); m = numel(idx);
coder.varsize('prof', [Inf, 1], [1, 0]);
prof = zeros(0, 1);
if n <= 3 || m < 3, return; end
buf = zeros(m, 1); nd = 0;
for k = 1:m
    a = idx(k); b = idx(mod(k, m) + 1);
    p0 = P(a, :); d0 = P(b, :) - p0;
    L = norm(d0);
    if b > a, j = (a + 1:b - 1)'; else, j = [(a + 1:n)'; (1:b - 1)']; end
    if isempty(j) || L == 0, continue; end
    dist = abs(-d0(2) * (P(j, 1) - p0(1)) + d0(1) * (P(j, 2) - p0(2))) / L;
    dmax = max(dist);
    if dmax > 0, nd = nd + 1; buf(nd) = round(dmax * 256) / 256; end
end
prof = buf(1:nd);
end
