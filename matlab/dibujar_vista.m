function img = dibujar_vista(izq, out, s, fps)
% La imagen que se ve en la pantalla de la Pi (360 x 1000 px):
%   a la izquierda, la cámara con el marco verde que encontró, la altura y los fps;
%   a la derecha, el tablero enderezado con la cuadrícula, el contorno de cada pieza y su letra
%   (fondo blanco = pieza blanca/azul, fondo negro = pieza negra/naranja).
% Todo se pinta píxel por píxel, con una letra de 5x7 hecha a mano.
HV = 360; WC = 640; WP = 360;
img = zeros(HV, WC + WP, 3, 'uint8');
[H, W, ~] = size(izq);

% ---- la cámara, reducida (tomando un píxel de cada tantos)
filas = 1 + floor((0:HV - 1) * H / HV);
cols = 1 + floor((0:WC - 1) * W / WC);
img(:, 1:WC, :) = izq(filas, cols, :);

% ---- el marco que encontró
if out.marco
    e = marco.esquinas(out.M, size(out.plano, 1));
    for k = 1:4
        k2 = mod(k, 4) + 1;
        img = linea(img, e(k, 1) * WC / W, e(k, 2) * HV / H, e(k2, 1) * WC / W, e(k2, 2) * HV / H, ...
                    uint8([0 255 0]), 1, WC);
    end
end

% ---- el tablero enderezado, con la cuadrícula y las piezas
x0 = WC;                                       % aquí empieza la mitad derecha
if out.estado == 0
    L = size(out.plano, 1);
    idx = 1 + floor((0:WP - 1) * L / WP);
    img(:, x0 + 1:x0 + WP, :) = out.plano(idx, idx, :);
    for g = 1:7                                  % líneas de la cuadrícula
        p = round(g * WP / 8);
        img(:, x0 + p, :) = 110;
        img(p, x0 + 1:x0 + WP, :) = 110;
    end
    esc = WP / L;
    for k = 1:out.n
        blanca = out.datos(k, 6) == 9;
        col = uint8([0 255 0]);
        if blanca, col = uint8([255 255 0]); end
        i0 = out.cont_ini(k);
        for j = i0:i0 + out.cont_n(k) - 1
            px = x0 + 1 + floor(out.cont_xy(j, 1) * esc);
            py = 1 + floor(out.cont_xy(j, 2) * esc);
            img = punto(img, px, py, col, 1, x0 + 1, x0 + WP);
        end
        % la letra de la pieza encima de su centro
        f = out.datos(k, 1); c = out.datos(k, 2);
        letra = upper(s(f * 8 + c + 1));
        cx = x0 + 1 + floor(out.datos(k, 4) * esc); cy = 1 + floor(out.datos(k, 5) * esc);
        if blanca
            img = texto(img, letra, cx - 6, cy - 8, 2, uint8([0 0 0]), uint8([255 255 255]));
        else
            img = texto(img, letra, cx - 6, cy - 8, 2, uint8([255 255 255]), uint8([0 0 0]));
        end
    end
end

% ---- los textos de arriba
if out.estado == 0
    if out.altura_mm > 0
        img = texto(img, ['H=', entero_a_texto(round(out.altura_mm)), 'MM'], 6, 6, 2, ...
                    uint8([255 255 255]), uint8([0 0 0]));
    end
elseif out.estado == 1
    img = texto(img, 'SIN MARCO', 6, 6, 2, uint8([255 255 255]), uint8([200 0 0]));
else
    img = texto(img, 'SIN POSE', 6, 6, 2, uint8([255 255 255]), uint8([200 0 0]));
end
d = round(fps * 10);
img = texto(img, ['FPS ', entero_a_texto(floor(d / 10)), '.', entero_a_texto(mod(d, 10))], ...
            WC - 110, 6, 2, uint8([255 255 255]), uint8([0 0 0]));
end

% ======================================================================== funciones para dibujar
function img = punto(img, x, y, col, r, xmin, xmax)
% Pinta un cuadrito centrado en (x, y), sin salirse de las columnas xmin..xmax.
[h, ~, ~] = size(img);
for yy = max(1, y - r):min(h, y + r)
    for xx = max(xmin, x - r):min(xmax, x + r)
        img(yy, xx, 1) = col(1); img(yy, xx, 2) = col(2); img(yy, xx, 3) = col(3);
    end
end
end

function img = linea(img, xa, ya, xb, yb, col, r, xmax)
% Una línea recta de (xa, ya) a (xb, yb), hecha de cuadritos.
n = max(2, ceil(max(abs(xb - xa), abs(yb - ya))) + 1);
for i = 0:n - 1
    t = i / (n - 1);
    img = punto(img, 1 + round(xa + t * (xb - xa)), 1 + round(ya + t * (yb - ya)), col, r, 1, xmax);
end
end

function img = texto(img, txt, x, y, esc, col, fondo)
% Escribe un texto con la letra de 5x7 (agrandada esc veces) sobre un rectángulo de color.
[h, w, ~] = size(img);
n = numel(txt);
for yy = max(1, y - 2):min(h, y + 7 * esc + 1)                  % primero el fondo
    for xx = max(1, x - 2):min(w, x + n * 6 * esc)
        img(yy, xx, 1) = fondo(1); img(yy, xx, 2) = fondo(2); img(yy, xx, 3) = fondo(3);
    end
end
for k = 1:n
    g = letra_5x7(txt(k));
    for fy = 1:7
        for fx = 1:5
            if g(fy, fx)
                for dy = 0:esc - 1
                    for dx = 0:esc - 1
                        yy = y + (fy - 1) * esc + dy; xx = x + (k - 1) * 6 * esc + (fx - 1) * esc + dx;
                        if yy >= 1 && yy <= h && xx >= 1 && xx <= w
                            img(yy, xx, 1) = col(1); img(yy, xx, 2) = col(2); img(yy, xx, 3) = col(3);
                        end
                    end
                end
            end
        end
    end
end
end

function t = entero_a_texto(v)
% Convierte un número entero a texto, dígito por dígito.
coder.varsize('t', [1, 12], [0, 1]);
v = max(0, floor(v));
if v == 0
    t = '0';
    return;
end
t = '';
while v > 0
    t = [char('0' + mod(v, 10)), t]; %#ok<AGROW>
    v = floor(v / 10);
end
end

function g = letra_5x7(c)
% El dibujo de cada letra en 5x7 píxeles (true = pintado). Solo están las que usamos:
% los dígitos, '.', '=', ' ' y A B C E F H I K M N O P Q R S.
switch c
    case '0', r = ['.###.'; '#...#'; '#..##'; '#.#.#'; '##..#'; '#...#'; '.###.'];
    case '1', r = ['..#..'; '.##..'; '..#..'; '..#..'; '..#..'; '..#..'; '.###.'];
    case '2', r = ['.###.'; '#...#'; '....#'; '...#.'; '..#..'; '.#...'; '#####'];
    case '3', r = ['####.'; '....#'; '....#'; '.###.'; '....#'; '....#'; '####.'];
    case '4', r = ['...#.'; '..##.'; '.#.#.'; '#..#.'; '#####'; '...#.'; '...#.'];
    case '5', r = ['#####'; '#....'; '####.'; '....#'; '....#'; '#...#'; '.###.'];
    case '6', r = ['..##.'; '.#...'; '#....'; '####.'; '#...#'; '#...#'; '.###.'];
    case '7', r = ['#####'; '....#'; '...#.'; '..#..'; '.#...'; '.#...'; '.#...'];
    case '8', r = ['.###.'; '#...#'; '#...#'; '.###.'; '#...#'; '#...#'; '.###.'];
    case '9', r = ['.###.'; '#...#'; '#...#'; '.####'; '....#'; '...#.'; '.##..'];
    case '.', r = ['.....'; '.....'; '.....'; '.....'; '.....'; '.##..'; '.##..'];
    case '=', r = ['.....'; '.....'; '#####'; '.....'; '#####'; '.....'; '.....'];
    case ' ', r = ['.....'; '.....'; '.....'; '.....'; '.....'; '.....'; '.....'];
    case 'A', r = ['.###.'; '#...#'; '#...#'; '#####'; '#...#'; '#...#'; '#...#'];
    case 'B', r = ['####.'; '#...#'; '#...#'; '####.'; '#...#'; '#...#'; '####.'];
    case 'C', r = ['.###.'; '#...#'; '#....'; '#....'; '#....'; '#...#'; '.###.'];
    case 'E', r = ['#####'; '#....'; '#....'; '####.'; '#....'; '#....'; '#####'];
    case 'F', r = ['#####'; '#....'; '#....'; '####.'; '#....'; '#....'; '#....'];
    case 'H', r = ['#...#'; '#...#'; '#...#'; '#####'; '#...#'; '#...#'; '#...#'];
    case 'I', r = ['.###.'; '..#..'; '..#..'; '..#..'; '..#..'; '..#..'; '.###.'];
    case 'K', r = ['#...#'; '#..#.'; '#.#..'; '##...'; '#.#..'; '#..#.'; '#...#'];
    case 'M', r = ['#...#'; '##.##'; '#.#.#'; '#.#.#'; '#...#'; '#...#'; '#...#'];
    case 'N', r = ['#...#'; '##..#'; '#.#.#'; '#..##'; '#...#'; '#...#'; '#...#'];
    case 'O', r = ['.###.'; '#...#'; '#...#'; '#...#'; '#...#'; '#...#'; '.###.'];
    case 'P', r = ['####.'; '#...#'; '#...#'; '####.'; '#....'; '#....'; '#....'];
    case 'Q', r = ['.###.'; '#...#'; '#...#'; '#...#'; '#.#.#'; '#..#.'; '.##.#'];
    case 'R', r = ['####.'; '#...#'; '#...#'; '####.'; '#.#..'; '#..#.'; '#...#'];
    case 'S', r = ['.####'; '#....'; '#....'; '.###.'; '....#'; '....#'; '####.'];
    otherwise, r = ['#####'; '#...#'; '#...#'; '#...#'; '#...#'; '#...#'; '#####'];
end
g = r == '#';
end
