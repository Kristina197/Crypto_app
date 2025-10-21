#include "/home/kristina/Cripto_app/include/bacon.h"
#include <iostream>
#include <fstream>
#include <map>
#include <vector>
#include <stdexcept>
#include <cstring>
#include <cstdint>

using namespace std;

static const map<unsigned char, string> nibble_to_bacon_map = {
    {0x0, "aaaaa"}, {0x1, "aaaab"}, {0x2, "aaaba"}, {0x3, "aaabb"},
    {0x4, "aabaa"}, {0x5, "aabab"}, {0x6, "aabba"}, {0x7, "aabbb"},
    {0x8, "abaaa"}, {0x9, "abaab"}, {0xA, "ababa"}, {0xB, "ababb"},
    {0xC, "abbaa"}, {0xD, "abbab"}, {0xE, "abbba"}, {0xF, "abbbb"}
};

// Обратное отображение (последовательности 'a' и 'b' на нибблы)
static map<string, unsigned char> bacon_to_nibble_map;
static bool is_reverse_map_initialized = false;

// Инициализация обратного отображения
static void initialize_reverse_map() {
    if (!is_reverse_map_initialized) {
        for (const auto& pair : nibble_to_bacon_map) {
            bacon_to_nibble_map[pair.second] = pair.first;
        }
        is_reverse_map_initialized = true;
    }
}

void validateInput(const string& text, const string& file_name, const string& pswd) {
    if (text.empty()) {
        throw runtime_error("Ошибка! Текст не может быть пустым");
    }
    if (file_name.empty()) {
        throw runtime_error("Ошибка! Имя файла не может быть пустым");
    }
    if (pswd.empty()) {
        throw runtime_error("Ошибка! Пароль не может быть пустым");
    }
}

void baconEncodeData(const string& input, size_t length, ofstream& out_file) {
    for (size_t i = 0; i < length; i++) {
        unsigned char c = input[i];
        
        // Разделяем байт на два ниббла
        unsigned char high_nibble = (c >> 4) & 0x0F;
        unsigned char low_nibble = c & 0x0F;
        
        // Получаем последовательности Бэкона для нибблов
        string high_bacon = nibble_to_bacon_map.at(high_nibble);
        string low_bacon = nibble_to_bacon_map.at(low_nibble);
        
        // Записываем последовательности Бэкона
        out_file.write(high_bacon.c_str(), high_bacon.length());
        out_file.write(low_bacon.c_str(), low_bacon.length());
    }
}

// Основная функция шифрования
extern "C" BACON_API string BaconEncrypt(const string& text, const string& file_name, const string& pswd) {
    ofstream out_file;
    
    try {
        validateInput(text, file_name, pswd);
        
        // Открываем файл в бинарном режиме
        out_file.open(file_name, ios::binary);
        if (!out_file.is_open()) {
            throw runtime_error("Ошибка! Невозможно открыть файл для записи");
        }

        // 1. Записываем длину пароля (1 байт)
        size_t pswd_len = pswd.length();
        out_file.put(static_cast<unsigned char>(pswd_len));

        // 2. Кодируем и записываем пароль алгоритмом Бэкона
        baconEncodeData(pswd, pswd_len, out_file);

        // 3. Кодируем и записываем основной текст
        baconEncodeData(text, text.length(), out_file);

        out_file.close();
        return file_name;
    }
    catch (const exception& e) {
        if (out_file.is_open()) out_file.close();
        throw runtime_error("Ошибка шифрования: " + string(e.what()));
    }
}

// Основная функция дешифрования
extern "C" BACON_API string BaconDecrypt(const string& input_file, const string& output_file, const string& pswd) {
    ifstream in_file(input_file, ios::binary);
    ofstream out_file;
    
    try {
        validateInput(input_file, output_file, pswd);
        initialize_reverse_map();
        
        // Определяем размер файла
        in_file.seekg(0, ios::end);
        size_t file_size = in_file.tellg();
        in_file.seekg(0, ios::beg);
        
        if (file_size == 0) {
            throw runtime_error("Ошибка! Входной файл пуст");
        }
        
        // 1. Читаем длину зашифрованного пароля
        unsigned char pswd_len_char = in_file.get();
        size_t pswd_len = static_cast<size_t>(pswd_len_char);
        
        if (pswd_len == 0 || pswd_len > 255) {
            throw runtime_error("Ошибка! Некорректная длина пароля");
        }
        
        // 2. Проверяем пароль (упрощенная версия)
        string actual_password;
        
        for (size_t i = 0; i < pswd_len; i++) {
            string bacon_sequence;
            
            // Читаем 10 символов Бэкона (5 для high nibble + 5 для low nibble)
            for (int j = 0; j < 10; j++) {
                char bacon_char = in_file.get();
                if (in_file.eof()) {
                    throw runtime_error("Ошибка: неожиданный конец файла при чтении пароля");
                }
                bacon_sequence += bacon_char;
            }
            
            // Декодируем один символ пароля
            string high_bacon = bacon_sequence.substr(0, 5);
            string low_bacon = bacon_sequence.substr(5, 5);
            
            if (bacon_to_nibble_map.find(high_bacon) == bacon_to_nibble_map.end() ||
                bacon_to_nibble_map.find(low_bacon) == bacon_to_nibble_map.end()) {
                throw runtime_error("Ошибка! Неверная последовательность Бекона в пароле: " + bacon_sequence);
            }
            
            unsigned char high_nibble = bacon_to_nibble_map[high_bacon];
            unsigned char low_nibble = bacon_to_nibble_map[low_bacon];
            unsigned char decoded_char = (high_nibble << 4) | low_nibble;
            
            actual_password += static_cast<char>(decoded_char);
        }
        
        // Проверяем пароль
        if (actual_password != pswd) {
            throw runtime_error("Ошибка! Неверный пароль.");
        }

        // 3. Открываем файл для записи
        out_file.open(output_file);
        if (!out_file.is_open()) {
            throw runtime_error("Ошибка! Невозможно открыть выходной файл");
        }

        // 4. Декодируем основной текст
        string current_bacon;
        unsigned char current_byte = 0;
        bool is_high_nibble = true;
        
        while (!in_file.eof()) {
            char bacon_char = in_file.get();
            if (in_file.eof()) break;
            
            current_bacon += bacon_char;
            
            // Когда набралось 5 символов Бэкона - декодируем ниббл
            if (current_bacon.length() == 5) {
                if (bacon_to_nibble_map.find(current_bacon) == bacon_to_nibble_map.end()) {
                    throw runtime_error("Ошибка: неверная последовательность Бекона в данных: " + current_bacon);
                }
                
                unsigned char nibble = bacon_to_nibble_map[current_bacon];
                
                if (is_high_nibble) {
                    current_byte = nibble << 4;
                    is_high_nibble = false;
                } else {
                    current_byte |= nibble;
                    out_file.put(static_cast<char>(current_byte));
                    is_high_nibble = true;
                    current_byte = 0;
                }
                
                current_bacon.clear();
            }
        }

        // Проверяем, что все данные были корректно декодированы
        if (!current_bacon.empty()) {
            throw runtime_error("Ошибка: остались необработанные символы Бекона");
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