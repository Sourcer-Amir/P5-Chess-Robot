function esq = esquinas_desde_homografia(M, lado)
% Las 4 esquinas en la imagen (sup-izq, sup-der, inf-der, inf-izq) a partir de M.
dst = [0, 0; lado - 1, 0; lado - 1, lado - 1; 0, lado - 1];
p = (M \ [dst, ones(4, 1)]')';
esq = p(:, 1:2) ./ p(:, 3);
end
