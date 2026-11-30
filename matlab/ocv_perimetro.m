function p = ocv_perimetro(P)
% cv2.arcLength(P, True): perimetro del poligono cerrado.
if size(P, 1) < 2, p = 0; return; end
D = P([2:end, 1], :) - P;
p = sum(sqrt(sum(D .^ 2, 2)));
end
