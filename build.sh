#!/bin/bash
set -e

ERROR_CODE=0
build_dir="build"

echo "Начало сборки для Linux/macOS..."

# Создаем директорию для сборки, если не существует
mkdir -p "$build_dir"

# ----------- Сборка библиотеки Caesar -----------
echo "Сборка Caesar..."
g++ -fPIC -shared -o "$build_dir/libcaesar.so" libs/caesar/caesar.cpp -Ilibs/caesar -std=c++17 -DCAESAR_EXPORTS || { echo "Ошибка сборки Caesar."; exit 1; }
echo "Caesar собран."

# ----------- Сборка библиотеки Atbash -----------
echo "Сборка Atbash..."
g++ -fPIC -shared -o "$build_dir/libatbash.so" libs/atbash/atbash.cpp -Ilibs/atbash -std=c++17 -DATBASH_EXPORTS || { echo "Ошибка сборки Atbash."; exit 1; }
echo "Atbash собран."

# ----------- Сборка библиотеки Vernam -----------
echo "Сборка Vernam..."
g++ -fPIC -shared -o "$build_dir/libvernam.so" libs/vernam/vernam.cpp -Ilibs/vernam -std=c++17 -DVERNAM_EXPORTS || { echo "Ошибка сборки Vernam."; exit 1; }
echo "Vernam собран."

# ----------- Сборка основного исполняемого файла -----------
echo "Сборка основного исполняемого файла..."
g++ -o "$build_dir/Crypt" src/main.cpp src/temp.cpp \
    -L"$build_dir" -lcaesar -latbash -lvernam \
    -std=c++17 || { echo "Ошибка сборки основного исполняемого файла."; exit 1; }
echo "Основной исполняемый файл собран."

echo "Сборка для Linux/macOS завершена. Исполняемый файл и библиотеки находятся в $build_dir/"
exit 0