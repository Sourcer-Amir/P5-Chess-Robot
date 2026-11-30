function idx = ocv_envolvente(P)
% Indices (en P, desde 1) de los vertices de la envolvente convexa, en el orden del
% contorno. Equivale a cv2.convexHull(P, returnPoints=False) sin puntos colineales.
% (Cadena monotona de Andrew.)
n = size(P, 1);
if n < 3, idx = (1:n)'; return; end
[~, ord] = sortrows([P, (1:n)']);
pila = zeros(2 * n, 1); k = 0;
for pasada = 1:2                       % 1: mitad inferior, 2: mitad superior
    base = k;
    for t = 1:n
        if pasada == 1, i = ord(t); else, i = ord(n - t + 1); end
        while k >= base + 2
            o = pila(k - 1); a = pila(k);         % giro (o, a, i) en linea: sin llamadas
            if (P(a, 1) - P(o, 1)) * (P(i, 2) - P(o, 2)) - (P(a, 2) - P(o, 2)) * (P(i, 1) - P(o, 1)) > 0
                break;
            end
            k = k - 1;
        end
        k = k + 1; pila(k) = i;
    end
    k = k - 1;                         % el ultimo se repite como primero de la otra mitad
end
idx = sort(pila(1:k));
if numel(idx) > 1                      % sin repetidos (contornos con puntos duplicados)
    idx = idx([true; diff(idx) ~= 0]);
end
end

