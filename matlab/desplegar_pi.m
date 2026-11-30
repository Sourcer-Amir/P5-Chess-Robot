% Compila vision_pi para la Raspberry Pi y lo deja alla como ejecutable (sin MATLAB en la Pi).
% Requiere: MATLAB Coder, MATLAB Support Package for Raspberry Pi Hardware (R2025b) y
% parametros_pi.m generado (python3 generar_parametros_pi.py).
% Uso, dentro de la carpeta matlab/:   desplegar_pi
IP = '100.108.89.60';
USUARIO = 'rasptommy';
CLAVE = '666777';
cd(fileparts(mfilename('fullpath')));
board = targetHardware('Raspberry Pi');
board.DeviceAddress = IP;
board.Username = USUARIO;
board.Password = CLAVE;
board.CoderConfig.EnableDynamicMemoryAllocation = true;   % plano y contornos cambian de tamano
deploy(board, 'vision_pi');
disp('Listo. En la Pi:  find ~/MATLAB_ws -name vision_pi.elf');
