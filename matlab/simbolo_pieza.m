function c = simbolo_pieza(forma, color)
% Forma -> pieza y color -> bando (igual que vision.PIEZA_POR_FORMA y BANDO_POR_COLOR de p4):
%   1 cruz = Rey (K) | 2 triangulo = Alfil (B) | 3 cuadrado = Peon (P)
%   4 circulo = Caballo (N) | 5 pentagono = Dama (Q) | 6 y = Torre (R)
% color 9 (azul) = blancas (mayuscula); 4, 5, 6 (rojo, naranja, amarillo) = negras (minuscula).
letras = 'KBPNQR';
if forma < 1 || forma > 6
    c = '*';
    return;
end
c = letras(forma);
if color ~= 9
    c = char(c + 32);                  % minuscula
end
end
