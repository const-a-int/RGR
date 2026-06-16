#include <iostream>
#include <fstream>
#include <cctype>
#include "vernam.h"

void process_data(std::vector<unsigned char>& data, const std::string& key, bool encrypt)
{
    if (key.empty()) {
        std::cerr << "Ошибка: Ключ не может быть пустым." << std::endl;
        return;
    }

    // Для Вернама шифрование и дешифрование одинаковы
    // Параметр encrypt не влияет на результат

    size_t key_length = key.size();
    for (size_t i = 0; i < data.size(); ++i) {
        unsigned char key_byte = static_cast<unsigned char>(key[i % key_length]);
        data[i] = data[i] ^ key_byte;
    }
}

void encrypt_file(const std::string& input_path, const std::string& output_path, const std::string& key)
{
    std::ifstream input_file(input_path, std::ios::binary);
    if (!input_file) {
        std::cerr << "Ошибка: Не удалось открыть входной файл: " << input_path << std::endl;
        return;
    }
    std::vector<unsigned char> buffer(std::istreambuf_iterator<char>(input_file), {});
    input_file.close();

    process_data(buffer, key, true);

    std::ofstream output_file(output_path, std::ios::binary);
    if (!output_file) {
        std::cerr << "Ошибка: Не удалось создать выходной файл: " << output_path << std::endl;
        return;
    }
    output_file.write(reinterpret_cast<const char*>(buffer.data()), buffer.size());
    output_file.close();
    std::cout << "Файл успешно зашифрован: " << output_path << std::endl;
}

void decrypt_file(const std::string& input_path, const std::string& output_path, const std::string& key)
{
    // Для Вернама шифрование и дешифрование идентичны
    encrypt_file(input_path, output_path, key);
}