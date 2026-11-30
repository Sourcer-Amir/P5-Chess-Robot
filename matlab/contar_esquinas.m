function [n, agudas] = contar_esquinas(P)
% Vertices y esquinas agudas (< 120 grados), igual que vision.contar_esquinas (solo para el log).
% Douglas-Peucker con pila en vez de recursion (mismo resultado).
D = diff([P; P(1, :)]);
tol = 0.01 * sum(sqrt(sum(D .^ 2, 2)));
d0 = sqrt((P(:, 1) - P(1, 1)) .^ 2 + (P(:, 2) - P(1, 2)) .^ 2);
[~, i2] = max(d0);
c1 = P(1:i2, :); c2 = [P(i2:end, :); P(1, :)];
k1 = dp_pila(c1, tol); k2 = dp_pila(c2, tol);
V = [c1(k1, :); c2(k2, :)];
quitar = false(size(V, 1), 1); quitar(sum(k1) + 1) = true; quitar(end) = true;
V = V(~quitar, :);
n = size(V, 1); agudas = 0;
if n < 3, return; end
a = V([2:n, 1], :) - V; b = V([n, 1:n - 1], :) - V;
den = sqrt(sum(a .^ 2, 2)) .* sqrt(sum(b .^ 2, 2)); den(den == 0) = 1e-10;
ang = acos(min(max(sum(a .* b, 2) ./ den, -1), 1)) * 180 / pi;
agudas = sum(ang < 120);
end

function keep = dp_pila(P, tol)
n = size(P, 1);
keep = false(n, 1); keep(1) = true; keep(n) = true;
if n < 3, return; end
coder.varsize('pila', [Inf, 2], [1, 0]);
pila = zeros(n, 2); tope = 1; pila(1, :) = [1, n];
while tope > 0
    i0 = pila(tope, 1); i1 = pila(tope, 2); tope = tope - 1;
    keep(i0) = true; keep(i1) = true;
    if i1 - i0 < 2, continue; end
    Q = P(i0:i1, :); a = Q(1, :); ab = Q(end, :) - a; L = sqrt(ab(1) ^ 2 + ab(2) ^ 2);
    if L == 0
        d = sqrt((Q(:, 1) - a(1)) .^ 2 + (Q(:, 2) - a(2)) .^ 2);
    else
        d = abs(ab(1) * (Q(:, 2) - a(2)) - ab(2) * (Q(:, 1) - a(1))) / L;
    end
    [dmax, i] = max(d);
    if dmax > tol
        im = i0 + i - 1;
        if tope + 2 > size(pila, 1), pila = [pila; zeros(n, 2)]; end %#ok<AGROW>
        pila(tope + 1, :) = [i0, im]; pila(tope + 2, :) = [im, i1]; tope = tope + 2;
    end
end
end
