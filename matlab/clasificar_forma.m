function f = clasificar_forma(r, u)
% Arbol de decision (igual que vision.clasificar_forma en Python), como numero:
% 1 cruz, 2 triangulo, 3 cuadrado, 4 circulo, 5 pentagono, 6 y.
if r.entrantes >= u.entrantes_cruz                 % Y o cruz: decide el relleno
    if r.relleno < u.relleno_y, f = 6; else, f = 1; end
    return;
end
if r.relleno < u.relleno_triangulo,        f = 2; return; end
if r.solidez < u.solidez_cruz,             f = 1; return; end
if r.relleno >= u.relleno_cuadrado,        f = 3; return; end
if r.vertices >= u.vertices_circulo,       f = 4; return; end
if r.vertices <= u.vertices_pentagono,     f = 5; return; end
if r.relleno >= u.relleno_circulo, f = 4; else, f = 5; end
end
