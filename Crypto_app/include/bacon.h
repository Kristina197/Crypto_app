#ifndef BACON_H
#define BACON_H

#include <string>

using namespace std;

#define BACON_API __attribute__((visibility("default")))

extern "C" {
    BACON_API string BaconEncrypt(const string& text, const string& file_name, const string& pswd);
    BACON_API string BaconDecrypt(const string& input_file, const string& output_file, const string& pswd);
}

#endif