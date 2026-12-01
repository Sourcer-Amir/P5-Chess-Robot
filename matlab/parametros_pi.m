function [K, cfg, cam_indice, cam_resolucion] = parametros_pi()
% Todos los números fijos de la visión. Quedan dentro del programa compilado, así que si
% cambias algo aquí hay que volver a correr desplegar_pi.
% K y dist son la calibración de fábrica de nuestra ZED (ojo izquierdo, resolución 2K).
K = [1070.28 0.0 1081.32; 0.0 1070.5 624.312; 0.0 0.0 1.0];
% Los umbrales para reconocer cada figura (los usa piezas.clasificar).
u = struct('entrantes_cruz', 2.0, 'profundidad_entrante', 0.06, 'relleno_triangulo', 0.675, ...
           'solidez_cruz', 0.955, 'relleno_cuadrado', 0.87, 'vertices_circulo', 8.0, ...
           'vertices_pentagono', 6.0, 'relleno_circulo', 0.775, 'eps_vertices', 0.025, 'relleno_y', 0.66);
% lado: tamaño del tablero enderezado; lado_marco_mm: medida real del marco; altura_cara_mm:
% altura de la cara de las piezas; verde: el rango HSV de la cinta; alfa: cuánto suavizar.
cfg = struct('lado', 800.0, 'lado_marco_mm', 234.8, 'altura_cara_mm', 5.0, ...
             'verde_bajo', [35.0 70.0 40.0], 'verde_alto', [89.0 255.0 255.0], ...
             'dist', [-0.0507349 0.0215087 0.00023685 -0.000739462 -0.00849305], ...
             'alfa', 0.3, 'reiniciar', true, 'umbrales', u);
cam_indice = 1;                    % la ZED, con los dos ojos a 2208x1242 cada uno
cam_resolucion = '4416x1242';
end
