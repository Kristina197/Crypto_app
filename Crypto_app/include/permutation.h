#ifndef PERMUTATION_H
#define PERMUTATION_H

#include <string>

using namespace std;

#define PERMUTATION_API __attribute__((visibility("default")))

extern "C" {
    PERMUTATION_API string PermutationEncrypt(const string& text, const string& key, 
                                           const string& file_name, const string& pswd);
    PERMUTATION_API string PermutationDecrypt(const string& input_file, const string& key,
                                           const string& output_file, const string& pswd);
}

#endif