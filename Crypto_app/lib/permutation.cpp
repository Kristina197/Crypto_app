#include "/home/kristina/Cripto_app/include/permutation.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <string>
#include <cstring>

using namespace std;

void validateInput(const string& text, const string& key, const string& file_name, const string& pswd) {
    if (text.empty()) {
        throw runtime_error("Ошибка! Текст(имя файла с текстом) не может быть пустым");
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

// Функция шифрования данных
void Encrypt(const string& input, size_t length, const string& key, size_t key_len, ofstream& out_file) {
    size_t rows = (length + key_len - 1) / key_len;
    vector<vector<unsigned char>> table(rows, vector<unsigned char>(key_len, 0));
    
    for (size_t i = 0; i < length; ++i) {
        table[i / key_len][i % key_len] = static_cast<unsigned char>(input[i]);
    }
    
    vector<pair<unsigned char, size_t>> keyOrder;
    for (size_t i = 0; i < key_len; ++i) {
        keyOrder.emplace_back(static_cast<unsigned char>(key[i]), i);
    }
    
    sort(keyOrder.begin(), keyOrder.end());
    
    for (const auto& pair : keyOrder) {
        size_t col = pair.second;
        for (size_t row = 0; row < rows; ++row) {
            out_file.put(table[row][col]);
        }
    }
}

// Функция дешифрования данных
string Decrypt(const string& ciphertext, size_t cipherLen, const string& key, size_t keyLen, size_t originalLen = 0) {
    size_t rows = cipherLen / keyLen;
    
    vector<pair<unsigned char, size_t>> keyOrder;
    for (size_t i = 0; i < keyLen; ++i) {
        keyOrder.emplace_back(static_cast<unsigned char>(key[i]), i);
    }
    
    sort(keyOrder.begin(), keyOrder.end());
    
    vector<vector<unsigned char>> table(rows, vector<unsigned char>(keyLen));
    
    size_t index = 0;
    for (const auto& pair : keyOrder) {
        size_t col = pair.second;
        for (size_t row = 0; row < rows; ++row) {
            if (index < cipherLen) {
                table[row][col] = static_cast<unsigned char>(ciphertext[index++]);
            }
        }
    }
    
    string plaintext;
    for (size_t row = 0; row < rows; ++row) {
        for (size_t col = 0; col < keyLen; ++col) {
            if (plaintext.length() < originalLen || originalLen == 0) {
                plaintext += static_cast<char>(table[row][col]);
            }
        }
    }
    
    // Если указана оригинальная длина, обрезаем до нее
    if (originalLen > 0 && plaintext.length() > originalLen) {
        plaintext = plaintext.substr(0, originalLen);
    }
    
    return plaintext;
}

// Основная функция шифрования
extern "C" PERMUTATION_API string PermutationEncrypt(const string& text, const string& key, 
                                     const string& file_name, const string& pswd) {
    ofstream out_file;
    
    try {
        validateInput(text, key, file_name, pswd);
        
        out_file.open(file_name, ios::binary);
        if (!out_file.is_open()) {
            throw runtime_error("Ошибка! Невозможно открыть выходной файл");
        }

        size_t pswd_len = pswd.length();
        if (pswd_len > 255) {
            throw runtime_error("Ошибка! Слишком длинный пароль");
        }
        out_file.put(static_cast<unsigned char>(pswd_len));

        // Шифруем и записываем пароль
        Encrypt(pswd, pswd_len, key, key.length(), out_file);

        // Шифруем и записываем основной текст
        Encrypt(text, text.length(), key, key.length(), out_file);

        out_file.close();
    
        return file_name;
    }
    catch (const exception& e) {
        if (out_file.is_open()) out_file.close();
        throw runtime_error("Ошибка шифрования: " + string(e.what()));
    }
}

// Основная функция дешифрования
extern "C" PERMUTATION_API string PermutationDecrypt(const string& input_file, const string& key, 
                                      const string& output_file, const string& pswd) {
    ifstream in_file(input_file, ios::binary);
    ofstream out_file;
    
    try {
        validateInput(input_file, key, output_file, pswd);
        
        if (!in_file.is_open()) {
            throw runtime_error("Ошибка! Невозможно открыть входной файл");
        }
        
        // Определяем размер файла
        in_file.seekg(0, ios::end);
        size_t file_size = in_file.tellg();
        in_file.seekg(0, ios::beg);
        
        if (file_size == 0) {
            throw runtime_error("Ошибка! Входной файл пуст");
        }
        
        // 1. Читаем длину пароля
        unsigned char pswd_len_char = in_file.get();
        size_t pswd_len = static_cast<size_t>(pswd_len_char);
        
        // 2. Вычисляем размер зашифрованного пароля
        size_t key_len = key.length();
        size_t encrypted_pswd_size = ((pswd_len + key_len - 1) / key_len) * key_len;
        
        if (1 + encrypted_pswd_size > file_size) {
            throw runtime_error("Ошибка! Некорректный формат файла");
        }
        
        // 3. Читаем зашифрованный пароль
        string encrypted_pswd(encrypted_pswd_size, '\0');
        in_file.read(&encrypted_pswd[0], encrypted_pswd_size);
        
        // 4. Дешифруем пароль (указываем оригинальную длину для обрезки padding'а)
        string decrypted_pswd = Decrypt(encrypted_pswd, encrypted_pswd_size, key, key_len, pswd_len);
        
        // 5. Проверяем пароль
        if (decrypted_pswd != pswd) {
            throw runtime_error("Ошибка! Неверный пароль. Ожидалось: '" + pswd + "', получено: '" + decrypted_pswd + "'");
        }
        
        // 6. Читаем оставшиеся данные (зашифрованный текст)
        size_t remaining_size = file_size - 1 - encrypted_pswd_size;
        string ciphertext(remaining_size, '\0');
        in_file.read(&ciphertext[0], remaining_size);
        
        // 7. Проверяем, что размер зашифрованного текста кратен длине ключа
        if (ciphertext.size() % key_len != 0) {
            throw runtime_error("Ошибка! Некорректный размер зашифрованных данных");
        }
        
        // 8. Дешифруем основной текст
        string plaintext = Decrypt(ciphertext, ciphertext.size(), key, key_len);
        
        // 9. Записываем результат
        out_file.open(output_file);
        if (!out_file.is_open()) {
            throw runtime_error("Ошибка! Невозможно открыть выходной файл");
        }
        out_file.write(plaintext.c_str(), plaintext.size());
        out_file.close();
        in_file.close();
        
        return output_file;
    }
    catch (const exception& e) {
        if (in_file.is_open()) in_file.close();
        if (out_file.is_open()) out_file.close();
        throw runtime_error("Ошибка дешифрования: " + string(e.what()));
    }
}