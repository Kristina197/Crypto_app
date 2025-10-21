#include "/home/kristina/Cripto_app/include/vigenere.h"
#include <fstream>
#include <stdexcept>
#include <cstring>

using namespace std;

void validateInput(const string& text, const string& key, const string& file_name, const string& pswd) {
    if (text.empty()) {
        throw runtime_error("Ошибка! Текст не может быть пустым");
    }
    if (key.empty()) {
        throw runtime_error("Ошибка! Ключ шифрования не может быть пустым");
    }
    if (file_name.empty()) {
        throw runtime_error("Ошибка! Имя файла не может быть пустым");
    }
    if (pswd.empty()) {
        throw runtime_error("Ошибка! Пароль не может быть пустым");
    }
}

// Шифрование данных алгоритмом Виженера
void vigenereEncryptData(const string& input, size_t length, 
                        const string& key, ofstream& out_file) {
    size_t key_len = key.length();
    for (size_t i = 0, key_idx = 0; i < length; i++) {
        unsigned char encrypted = (static_cast<unsigned char>(input[i]) 
                               + static_cast<unsigned char>(key[key_idx % key_len])) % 256;
        out_file.put(encrypted);
        key_idx++;
    }
}

// Дешифрование данных алгоритмом Виженера
void vigenereDecryptData(ifstream& in_file, size_t len,
                        const string& key, ofstream& out_file) {
    size_t key_len = key.length();
    for (size_t i = 0, key_idx = 0; i < len; i++) {
        unsigned char c = in_file.get();
        // Формула дешифрования: (C - K + 256) mod 256
        unsigned char decrypted = (static_cast<unsigned char>(c) 
                               - static_cast<unsigned char>(key[key_idx % key_len])+ 256) % 256;
        out_file << decrypted;
        key_idx++;
    }
}

// Основная функция шифрования
extern "C" VIGENERE_API string VigenereEncrypt(const string& text, const string& key, 
                                     const string& file_name, const string& pswd) {
    ofstream out_file;
    
    try {
        validateInput(text, key, file_name, pswd);
        
        // Открываем файл в бинарном режиме
        out_file.open(file_name, ios::binary);
        if (!out_file.is_open()) {
            throw runtime_error("Ошибка: невозможно открыть файл для записи");
        }
  // 1. Записываем длину пароля (1 байт)
        size_t pswd_len = pswd.length();
        out_file.put(static_cast<unsigned char>(pswd_len));

        // 2. Шифруем и записываем пароль алгоритмом Виженера
        vigenereEncryptData(pswd, pswd_len, key, out_file);

        // 3. Шифруем и записываем основной текст
        vigenereEncryptData(text, text.length(), key, out_file);

        out_file.close();
        return file_name;
    }
    catch (const exception& e) {
        if (out_file.is_open()) out_file.close();
        throw runtime_error("Ошибка шифрования: " + string(e.what()));
    }
}
// Основная функция дешифрования
extern "C" VIGENERE_API string VigenereDecrypt(const string& input_file, const string& key,
                                     const string& output_file, const string& pswd) {
    ifstream in_file(input_file, ios::binary);
    ofstream out_file;
    
    try {
        validateInput(input_file, key, output_file, pswd);
        
        // Определяем размер файла
        in_file.seekg(0, ios::end);
        size_t file_size = in_file.tellg();
        in_file.seekg(0, ios::beg);
        
        if (file_size == 0) {
            throw runtime_error("Ошибка: входной файл пуст");
        }
        
        // 1. Читаем длину зашифрованного пароля
        unsigned char pswd_len_char = in_file.get();
        size_t pswd_len = static_cast<size_t>(pswd_len_char);
        
        if (pswd_len > file_size - 1) {
            throw runtime_error("Ошибка: некорректный формат файла");
        }

        // 2. Проверяем пароль (но НЕ увеличиваем key_idx для основного текста)
        string decrypted_pswd;
        
        for (size_t i = 0; i < pswd_len; i++) {
            unsigned char c = in_file.get();
            if (in_file.eof()) {
                throw runtime_error("Ошибка: неожиданный конец файла");
            }
            // Временная переменная для индекса ключа при дешифровании пароля
            size_t temp_key_idx = i;
            unsigned char decrypted_char = (c - static_cast<unsigned char>(key[temp_key_idx % key.length()]) + 256) % 256;
            decrypted_pswd += decrypted_char;
        }
        
        if (decrypted_pswd != pswd) {
            throw runtime_error("Ошибка: неверный пароль");
        }

        // 3. Открываем файл для записи
        out_file.open(output_file);
        if (!out_file.is_open()) {
            throw runtime_error("Ошибка: невозможно открыть выходной файл");
        }

        // 4. Дешифруем основной текст с НАЧАЛА ключа
        size_t key_idx = 0; // Начинаем с начала ключа!
        while (!in_file.eof()) {
            unsigned char c = in_file.get();
            if (in_file.eof()) break;
            
            unsigned char decrypted = (c - static_cast<unsigned char>(key[key_idx % key.length()]) + 256) % 256;
            out_file.put(decrypted);
            key_idx++;
        }

        out_file.close();
        in_file.close();
        return output_file;
    }
    catch (const exception& e) {
        if (out_file.is_open()) out_file.close();
        if (in_file.is_open()) in_file.close();
        throw runtime_error("Ошибка дешифрования: " + string(e.what()));
    }
}