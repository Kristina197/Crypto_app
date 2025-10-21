#include "/home/kristina/Cripto_app/include/open_file.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <limits> 

using namespace std;

string OpenFile() {
    string path;
    cout << "Введите путь к файлу: ";
    getline(cin, path);

    ifstream file(path, ios::binary);

    if (!file.is_open()) {
        throw runtime_error("Ошибка! Невозможно открыть файл по пути: " + path);
    }

    cout << "Файл успешно открыт!" << endl;

    string text((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());

    file.close();
    return text;
}