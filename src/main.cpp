#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <memory>
#include <stdexcept>
#include <iomanip>
#include <sstream>
#include "temp.h"

#ifdef _WIN32
#include <windows.h>
#else
#include <dlfcn.h>
#endif

// Определение типов указателей на функции для библиотек
using ProcessDataFunc = void (*)(std::vector<unsigned char>&, const std::string&, bool);
using FileFunc = void (*)(const std::string&, const std::string&, const std::string&);

//==================================================================
// МЕНЮ ШИФРА ЦЕЗАРЯ
//==================================================================
void caesar_menu()
{
    void* handle = nullptr;
    ProcessDataFunc process_data_ptr = nullptr;
    FileFunc encrypt_file_ptr = nullptr;
    FileFunc decrypt_file_ptr = nullptr;

#ifdef _WIN32
    handle = LoadLibraryA("caesar.dll");
#else
    handle = dlopen("./libcaesar.so", RTLD_LAZY);
#endif

    if (!handle) {
        std::cerr << u8"Ошибка: Не удалось загрузить библиотеку Цезаря.\n";
        return;
    }

#ifdef _WIN32
    process_data_ptr = (ProcessDataFunc)GetProcAddress((HMODULE)handle, "process_data");
    encrypt_file_ptr = (FileFunc)GetProcAddress((HMODULE)handle, "encrypt_file");
    decrypt_file_ptr = (FileFunc)GetProcAddress((HMODULE)handle, "decrypt_file");
#else
    process_data_ptr = (ProcessDataFunc)dlsym(handle, "process_data");
    encrypt_file_ptr = (FileFunc)dlsym(handle, "encrypt_file");
    decrypt_file_ptr = (FileFunc)dlsym(handle, "decrypt_file");
#endif

    if (!process_data_ptr || !encrypt_file_ptr || !decrypt_file_ptr) {
        std::cerr << u8"Ошибка: Не удалось найти функцию(и) в библиотеке.\n";
#ifdef _WIN32
        FreeLibrary((HMODULE)handle);
#else
        dlclose(handle);
#endif
        return;
    }

    std::cout << u8"\n>>>> шифр Цезаря <<<<\n";
    std::cout << u8"1. Шифрование файла\n";
    std::cout << u8"2. Дешифрование файла\n";
    std::cout << u8"3. Шифрование текста\n";
    std::cout << u8"4. Дешифрование текста\n";
    std::cout << u8"0. Назад в главное меню\n";

    int choice = menu_choice(0, 4);
    if (choice == 0) {
#ifdef _WIN32
        FreeLibrary((HMODULE)handle);
#else
        dlclose(handle);
#endif
        return;
    }

    std::string in_path, out_path, text, key, result;

    switch (choice) {
        case 1: { // Шифрование файла
            std::cout << u8"Введите путь к исходному файлу: ";
            std::getline(std::cin, in_path);
            std::cout << u8"Введите путь к целевому файлу: ";
            std::getline(std::cin, out_path);
            std::cout << u8"Введите ключ (число от 1 до 255): ";
            std::getline(std::cin, key);
            try {
                encrypt_file_ptr(in_path, out_path, key);
                std::cout << u8"Операция с файлом завершена.\n";
            } catch (const std::exception& e) {
                std::cerr << u8"Ошибка при работе с файлом: " << e.what() << std::endl;
            }
            break;
        }
        case 2: { // Дешифрование файла
            std::cout << u8"Введите путь к исходному файлу: ";
            std::getline(std::cin, in_path);
            std::cout << u8"Введите путь к целевому файлу: ";
            std::getline(std::cin, out_path);
            std::cout << u8"Введите ключ (число от 1 до 255): ";
            std::getline(std::cin, key);
            try {
                decrypt_file_ptr(in_path, out_path, key);
                std::cout << u8"Операция с файлом завершена.\n";
            } catch (const std::exception& e) {
                std::cerr << u8"Ошибка при работе с файлом: " << e.what() << std::endl;
            }
            break;
        }
        case 3: { // Шифрование текста
            std::cout << u8"Введите текст для обработки: ";
            std::getline(std::cin, text);
            std::cout << u8"Введите ключ (число от 1 до 255): ";
            std::getline(std::cin, key);
            std::vector<unsigned char> data(text.begin(), text.end());
            process_data_ptr(data, key, true);
            result = std::string(data.begin(), data.end());
            std::cout << u8"Результат: " << result << std::endl;
            std::cout << u8"HEX: ";
            for (unsigned char c : data) {
                std::cout << std::hex << std::setw(2) << std::setfill('0') << (int)c;
            }
            std::cout << std::dec << std::endl;
            break;
        }
        case 4: { // Дешифрование текста
            std::vector<unsigned char> data;
            std::cout << u8"Выберите способ ввода зашифрованного текста:\n";
            std::cout << u8"1. Обычный текст\n";
            std::cout << u8"2. HEX-строка\n";
            int input_type = menu_choice(1, 2);

            if (input_type == 1) {
                std::cout << u8"Введите зашифрованный текст: ";
                std::getline(std::cin, text);
                data.assign(text.begin(), text.end());
            } else {
                std::cout << u8"Введите зашифрованный текст в HEX-формате: ";
                std::getline(std::cin, text);
                data.clear();
                for (size_t i = 0; i + 1 < text.size(); i += 2) {
                    std::string byteStr = text.substr(i, 2);
                    unsigned char byte = (unsigned char)std::stoi(byteStr, nullptr, 16);
                    data.push_back(byte);
                }
            }
            std::cout << u8"Введите ключ (число от 1 до 255): ";
            std::getline(std::cin, key);
            process_data_ptr(data, key, false);
            result = std::string(data.begin(), data.end());
            std::cout << u8"Результат: " << result << std::endl;
            break;
        }
    }

#ifdef _WIN32
    FreeLibrary((HMODULE)handle);
#else
    dlclose(handle);
#endif
}

//==================================================================
// МЕНЮ ШИФРА АТБАШ
//==================================================================
void atbash_menu()
{
    void* handle = nullptr;
    ProcessDataFunc process_data_ptr = nullptr;
    FileFunc encrypt_file_ptr = nullptr;
    FileFunc decrypt_file_ptr = nullptr;

#ifdef _WIN32
    handle = LoadLibraryA("atbash.dll");
#else
    handle = dlopen("./libatbash.so", RTLD_LAZY);
#endif

    if (!handle) {
        std::cerr << u8"Ошибка: Не удалось загрузить библиотеку Атбаш.\n";
        return;
    }

#ifdef _WIN32
    process_data_ptr = (ProcessDataFunc)GetProcAddress((HMODULE)handle, "process_data");
    encrypt_file_ptr = (FileFunc)GetProcAddress((HMODULE)handle, "encrypt_file");
    decrypt_file_ptr = (FileFunc)GetProcAddress((HMODULE)handle, "decrypt_file");
#else
    process_data_ptr = (ProcessDataFunc)dlsym(handle, "process_data");
    encrypt_file_ptr = (FileFunc)dlsym(handle, "encrypt_file");
    decrypt_file_ptr = (FileFunc)dlsym(handle, "decrypt_file");
#endif

    if (!process_data_ptr || !encrypt_file_ptr || !decrypt_file_ptr) {
        std::cerr << u8"Ошибка: Не удалось найти функцию(и) в библиотеке.\n";
#ifdef _WIN32
        FreeLibrary((HMODULE)handle);
#else
        dlclose(handle);
#endif
        return;
    }

    std::cout << u8"\n>>>> шифр Атбаш <<<<\n";
    std::cout << u8"1. Шифрование файла\n";
    std::cout << u8"2. Дешифрование файла\n";
    std::cout << u8"3. Шифрование текста\n";
    std::cout << u8"4. Дешифрование текста\n";
    std::cout << u8"0. Назад в главное меню\n";

    int choice = menu_choice(0, 4);
    if (choice == 0) {
#ifdef _WIN32
        FreeLibrary((HMODULE)handle);
#else
        dlclose(handle);
#endif
        return;
    }

    std::string in_path, out_path, text, result;

    switch (choice) {
        case 1: { // Шифрование файла
            std::cout << u8"Введите путь к исходному файлу: ";
            std::getline(std::cin, in_path);
            std::cout << u8"Введите путь к целевому файлу: ";
            std::getline(std::cin, out_path);
            std::cout << u8"Ключ для Атбаш не требуется.\n";
            try {
                encrypt_file_ptr(in_path, out_path, "");
                std::cout << u8"Операция с файлом завершена.\n";
            } catch (const std::exception& e) {
                std::cerr << u8"Ошибка при работе с файлом: " << e.what() << std::endl;
            }
            break;
        }
        case 2: { // Дешифрование файла
            std::cout << u8"Введите путь к исходному файлу: ";
            std::getline(std::cin, in_path);
            std::cout << u8"Введите путь к целевому файлу: ";
            std::getline(std::cin, out_path);
            std::cout << u8"Ключ для Атбаш не требуется.\n";
            try {
                decrypt_file_ptr(in_path, out_path, "");
                std::cout << u8"Операция с файлом завершена.\n";
            } catch (const std::exception& e) {
                std::cerr << u8"Ошибка при работе с файлом: " << e.what() << std::endl;
            }
            break;
        }
        case 3: { // Шифрование текста
            std::cout << u8"Введите текст для обработки: ";
            std::getline(std::cin, text);
            std::cout << u8"Ключ для Атбаш не требуется.\n";
            std::vector<unsigned char> data(text.begin(), text.end());
            process_data_ptr(data, "", true);
            result = std::string(data.begin(), data.end());
            std::cout << u8"Результат: " << result << std::endl;
            std::cout << u8"HEX: ";
            for (unsigned char c : data) {
                std::cout << std::hex << std::setw(2) << std::setfill('0') << (int)c;
            }
            std::cout << std::dec << std::endl;
            break;
        }
        case 4: { // Дешифрование текста
            std::vector<unsigned char> data;
            std::cout << u8"Выберите способ ввода зашифрованного текста:\n";
            std::cout << u8"1. Обычный текст\n";
            std::cout << u8"2. HEX-строка\n";
            int input_type = menu_choice(1, 2);

            if (input_type == 1) {
                std::cout << u8"Введите зашифрованный текст: ";
                std::getline(std::cin, text);
                data.assign(text.begin(), text.end());
            } else {
                std::cout << u8"Введите зашифрованный текст в HEX-формате: ";
                std::getline(std::cin, text);
                data.clear();
                for (size_t i = 0; i + 1 < text.size(); i += 2) {
                    std::string byteStr = text.substr(i, 2);
                    unsigned char byte = (unsigned char)std::stoi(byteStr, nullptr, 16);
                    data.push_back(byte);
                }
            }
            std::cout << u8"Ключ для Атбаш не требуется.\n";
            process_data_ptr(data, "", false);
            result = std::string(data.begin(), data.end());
            std::cout << u8"Результат: " << result << std::endl;
            break;
        }
    }

#ifdef _WIN32
    FreeLibrary((HMODULE)handle);
#else
    dlclose(handle);
#endif
}

//==================================================================
// МЕНЮ ШИФРА ВЕРНАМА
//==================================================================
void vernam_menu()
{
    void* handle = nullptr;
    ProcessDataFunc process_data_ptr = nullptr;
    FileFunc encrypt_file_ptr = nullptr;
    FileFunc decrypt_file_ptr = nullptr;

#ifdef _WIN32
    handle = LoadLibraryA("vernam.dll");
#else
    handle = dlopen("./libvernam.so", RTLD_LAZY);
#endif

    if (!handle) {
        std::cerr << u8"Ошибка: Не удалось загрузить библиотеку Вернама.\n";
        return;
    }

#ifdef _WIN32
    process_data_ptr = (ProcessDataFunc)GetProcAddress((HMODULE)handle, "process_data");
    encrypt_file_ptr = (FileFunc)GetProcAddress((HMODULE)handle, "encrypt_file");
    decrypt_file_ptr = (FileFunc)GetProcAddress((HMODULE)handle, "decrypt_file");
#else
    process_data_ptr = (ProcessDataFunc)dlsym(handle, "process_data");
    encrypt_file_ptr = (FileFunc)dlsym(handle, "encrypt_file");
    decrypt_file_ptr = (FileFunc)dlsym(handle, "decrypt_file");
#endif

    if (!process_data_ptr || !encrypt_file_ptr || !decrypt_file_ptr) {
        std::cerr << u8"Ошибка: Не удалось найти функцию(и) в библиотеке.\n";
#ifdef _WIN32
        FreeLibrary((HMODULE)handle);
#else
        dlclose(handle);
#endif
        return;
    }

    std::cout << u8"\n>>>> шифр Вернама <<<<\n";
    std::cout << u8"1. Шифрование файла\n";
    std::cout << u8"2. Дешифрование файла\n";
    std::cout << u8"3. Шифрование текста\n";
    std::cout << u8"4. Дешифрование текста\n";
    std::cout << u8"0. Назад в главное меню\n";

    int choice = menu_choice(0, 4);
    if (choice == 0) {
#ifdef _WIN32
        FreeLibrary((HMODULE)handle);
#else
        dlclose(handle);
#endif
        return;
    }

    std::string in_path, out_path, text, key, result;

    switch (choice) {
        case 1: { // Шифрование файла
            std::cout << u8"Введите путь к исходному файлу: ";
            std::getline(std::cin, in_path);
            std::cout << u8"Введите путь к целевому файлу: ";
            std::getline(std::cin, out_path);
            std::cout << u8"Введите ключ (строка): ";
            std::getline(std::cin, key);
            try {
                encrypt_file_ptr(in_path, out_path, key);
                std::cout << u8"Операция с файлом завершена.\n";
            } catch (const std::exception& e) {
                std::cerr << u8"Ошибка при работе с файлом: " << e.what() << std::endl;
            }
            break;
        }
        case 2: { // Дешифрование файла
            std::cout << u8"Введите путь к исходному файлу: ";
            std::getline(std::cin, in_path);
            std::cout << u8"Введите путь к целевому файлу: ";
            std::getline(std::cin, out_path);
            std::cout << u8"Введите ключ (строка): ";
            std::getline(std::cin, key);
            try {
                decrypt_file_ptr(in_path, out_path, key);
                std::cout << u8"Операция с файлом завершена.\n";
            } catch (const std::exception& e) {
                std::cerr << u8"Ошибка при работе с файлом: " << e.what() << std::endl;
            }
            break;
        }
        case 3: { // Шифрование текста
            std::cout << u8"Введите текст для обработки: ";
            std::getline(std::cin, text);
            std::cout << u8"Введите ключ (строка): ";
            std::getline(std::cin, key);
            std::vector<unsigned char> data(text.begin(), text.end());
            process_data_ptr(data, key, true);
            result = std::string(data.begin(), data.end());
            std::cout << u8"Результат: " << result << std::endl;
            std::cout << u8"HEX: ";
            for (unsigned char c : data) {
                std::cout << std::hex << std::setw(2) << std::setfill('0') << (int)c;
            }
            std::cout << std::dec << std::endl;
            break;
        }
        case 4: { // Дешифрование текста
            std::vector<unsigned char> data;
            std::cout << u8"Выберите способ ввода зашифрованного текста:\n";
            std::cout << u8"1. Обычный текст\n";
            std::cout << u8"2. HEX-строка\n";
            int input_type = menu_choice(1, 2);

            if (input_type == 1) {
                std::cout << u8"Введите зашифрованный текст: ";
                std::getline(std::cin, text);
                data.assign(text.begin(), text.end());
            } else {
                std::cout << u8"Введите зашифрованный текст в HEX-формате: ";
                std::getline(std::cin, text);
                data.clear();
                for (size_t i = 0; i + 1 < text.size(); i += 2) {
                    std::string byteStr = text.substr(i, 2);
                    unsigned char byte = (unsigned char)std::stoi(byteStr, nullptr, 16);
                    data.push_back(byte);
                }
            }
            std::cout << u8"Введите ключ (строка): ";
            std::getline(std::cin, key);
            process_data_ptr(data, key, false);
            result = std::string(data.begin(), data.end());
            std::cout << u8"Результат: " << result << std::endl;
            break;
        }
    }

#ifdef _WIN32
    FreeLibrary((HMODULE)handle);
#else
    dlclose(handle);
#endif
}

//==================================================================
// ГЛАВНАЯ ФУНКЦИЯ
//==================================================================
int main()
{
    setup_windows_console();
    std::cout << u8"Добро пожаловать в программу шифрования и дешифрования!\n";

    while (true) {
        std::cout << u8"===== CRYPT v1.0 =====\n";
        std::cout << u8"Способ шифрования:\n";
        std::cout << u8"1. Цезарь\n";
        std::cout << u8"2. Атбаш\n";
        std::cout << u8"3. Вернам\n";
        std::cout << u8"0. Выход\n";

        int choice = menu_choice(0, 3);
        switch (choice) {
            case 0:
                std::cout << u8"Выход из программы.\n";
                return 0;
            case 1:
                caesar_menu();
                break;
            case 2:
                atbash_menu();
                break;
            case 3:
                vernam_menu();
                break;
            default:
                std::cout << u8"Неверный выбор.\n";
                break;
        }
    }
    return 0;
}