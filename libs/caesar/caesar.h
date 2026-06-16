#ifndef CAESAR_H
#define CAESAR_H

#include <string>
#include <vector>

#if defined(_WIN32)
    #if defined(CAESAR_EXPORTS)
        #define CAESAR_API __declspec(dllexport)
    #else
        #define CAESAR_API __declspec(dllimport)
    #endif
#else
    #define CAESAR_API
#endif

extern "C" {
    CAESAR_API void process_data(std::vector<unsigned char>& data, const std::string& key, bool encrypt);
    CAESAR_API void encrypt_file(const std::string& input_path, const std::string& output_path, const std::string& key);
    CAESAR_API void decrypt_file(const std::string& input_path, const std::string& output_path, const std::string& key);
}

#endif // CAESAR_H