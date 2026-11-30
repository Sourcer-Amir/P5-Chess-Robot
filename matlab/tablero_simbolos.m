function s = tablero_simbolos(out)
% Las 64 casillas como texto (fila 0..7 del plano, columna 0..7, por filas): '.' vacia,
% o el simbolo de la pieza (simbolo_pieza). Sin marco o sin pose: todo '.'.
s = repmat('.', 1, 64);
if out.estado ~= 0, return; end
for k = 1:out.n
    f = out.datos(k, 1); c = out.datos(k, 2);
    if f >= 0 && f <= 7 && c >= 0 && c <= 7
        s(f * 8 + c + 1) = simbolo_pieza(out.datos(k, 3), out.datos(k, 13));
    end
end
end
