#ifndef VIGENERE_H
#define VIGENERE_H

#include <string>

using namespace std;

#define VIGENERE_API __attribute__((visibility("default")))

extern "C" {
    VIGENERE_API string VigenereEncrypt(const string& text, const string& key, 
                                           const string& file_name, const string& pswd);
    VIGENERE_API string VigenereDecrypt(const string& input_file, const string& key,
                                           const string& output_file, const string& pswd);
}

#endif