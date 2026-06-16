@echo off
set build_dir=build

echo Начало сборки для Windows...

if not exist "%build_dir%" mkdir "%build_dir%"

echo Сборка Caesar...
g++ -shared -o "%build_dir%\caesar.dll" libs\caesar\caesar.cpp -Ilibs\caesar -std=c++17 -DCAESAR_EXPORTS
if errorlevel 1 goto error

echo Сборка Atbash...
g++ -shared -o "%build_dir%\atbash.dll" libs\atbash\atbash.cpp -Ilibs\atbash -std=c++17 -DATBASH_EXPORTS
if errorlevel 1 goto error

echo Сборка Vernam...
g++ -shared -o "%build_dir%\vernam.dll" libs\vernam\vernam.cpp -Ilibs\vernam -std=c++17 -DVERNAM_EXPORTS
if errorlevel 1 goto error

echo Сборка основного исполняемого файла...
g++ -o "%build_dir%\Crypt.exe" src\main.cpp src\temp.cpp -L"%build_dir%" -lcaesar -latbash -lvernam -std=c++17
if errorlevel 1 goto error

echo Сборка для Windows завершена. Исполняемый файл и библиотеки находятся в %build_dir%\
pause
exit /b 0

:error
echo Ошибка сборки.
pause
exit /b 1