#ifndef OPEN_FILE_H
#define OPEN_FILE_H

#include <string>

using namespace std;

#define OPEN_FILE_API __attribute__((visibility("default")))

extern "C" {
    OPEN_FILE_API string OpenFile();
}

#endif