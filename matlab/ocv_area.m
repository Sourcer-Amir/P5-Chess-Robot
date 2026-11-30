function a = ocv_area(P)
% cv2.contourArea: area del poligono (formula del cordon), sin signo.
if size(P, 1) < 3, a = 0; return; end
x = P(:, 1); y = P(:, 2);
a = abs(sum(x .* y([2:end, 1]) - x([2:end, 1]) .* y)) / 2;
end
