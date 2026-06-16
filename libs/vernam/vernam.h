#ifndef VERNAM_H
#define VERNAM_H

#include <string>
#include <vector>

#if defined(_WIN32)
    #if defined(VERNAM_EXPORTS)
        #define VERNAM_API __declspec(dllexport)
    #else
        #define VERNAM_API __declspec(dllimport)
    #endif
#else
    #define VERNAM_API
#endif

extern "C" {
    VERNAM_API void process_data(std::vector<unsigned char>& data, const std::string& key, bool encrypt);
    VERNAM_API void encrypt_file(const std::string& input_path, const std::string& output_path, const std::string& key);
    VERNAM_API void decrypt_file(const std::string& input_path, const std::string& output_path, const std::string& key);
}

#endif // VERNAM_H