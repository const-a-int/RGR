#ifndef ATBASH_H
#define ATBASH_H

#include <string>
#include <vector>

#if defined(_WIN32)
    #if defined(ATBASH_EXPORTS)
        #define ATBASH_API __declspec(dllexport)
    #else
        #define ATBASH_API __declspec(dllimport)
    #endif
#else
    #define ATBASH_API
#endif

extern "C" {
    ATBASH_API void process_data(std::vector<unsigned char>& data, const std::string& key, bool encrypt);
    ATBASH_API void encrypt_file(const std::string& input_path, const std::string& output_path, const std::string& key);
    ATBASH_API void decrypt_file(const std::string& input_path, const std::string& output_path, const std::string& key);
}

#endif // ATBASH_H