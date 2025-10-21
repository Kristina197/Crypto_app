#include "/home/kristina/Cripto_app/include/vigenere.h"
#include "/home/kristina/Cripto_app/include/open_file.h"
#include <iostream>
#include <limits>

using namespace std;

void vigenere_ciph() {
    while (true){
        try{
            cout << "--- Шифр Вижинера ---" << endl;
            cout << "1. Зашифровать" << endl;
            cout << "2. Дешифровать" << endl;
            cout << "3. Назад" << endl;
            cout << "Ваш выбор: ";

            int input;
            cin >> input;
            
            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Неверный выбор! Пожалуйста, введите число от 1 до 3" << endl;
                continue;
            }
            
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            switch (input) {
                case 1:{
                    cout << "--- Шифрование шифром Вижинера ---" << endl;
                    cout << "1. Зашифровать текст" << endl;
                    cout << "2. Зашифровать файл" << endl;
                    cout << "Ваш выбор: ";

                    int choice;
                    cin >> choice;
                    
                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "Неверный выбор! Пожалуйста, введите 1 или 2" << endl;
                        break;
                    }
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');

                    if (choice == 1){
                        cout << "Введите текст, который хотите зашифровать: ";
                        string text;
                        getline(cin, text);

                        cout << "Введите ключ, для шифрования текста: ";
                        string key;
                        getline(cin, key);

                        cout << "Введите имя файла, в котором будет храниться зашифрованный текст: ";
                        string file_name;
                        getline(cin, file_name);

                        cout << "Придумайте пароль для доступа к дешифрованию (обязательно его запомните!): ";
                        string pswd;
                        getline(cin, pswd);

                        string result = VigenereEncrypt(text, key, file_name, pswd);
                        cout << "Текст успешно зашифрован! Файл: " << result << endl;

                        break;
                    }
                    else if (choice == 2) {
                        string text;
                        text = OpenFile();

                        cout << "Введите ключ, для шифрования текста: ";
                        string key;
                        getline(cin, key);

                        cout << "Введите имя файла, в котором будет храниться зашифрованный текст: ";
                        string file_name;
                        getline(cin, file_name);

                        cout << "Придумайте пароль для доступа к дешифрованию (обязательно его запомните!): ";
                        string pswd;
                        getline(cin, pswd);

                        string result = VigenereEncrypt(text, key, file_name, pswd);
                        cout << "Текст успешно зашифрован! Файл: " << result << endl;
                    }
                    else {
                        cout << "Неверный выбор! Пожалуйста, введите 1 или 2." << endl;
                    }
                    break;
                }
                    
                case 2:{
                    cout << "--- Дешифрование шифра Вижинера ---" << endl;
                    cout << "Введите имя файла, который хотите дешифровать: ";
                    string input_file;
                    getline(cin, input_file);

                    cout << "Введите ключ, для дешифрования: ";
                    string key;
                    getline(cin, key);

                    cout << "Введите имя файла, в котором будет храниться дешифрованный текст: ";
                    string output_file;
                    getline(cin, output_file);

                    cout << "Введите пароль для доступа к дешифрованию: ";
                    string pswd;
                    getline(cin, pswd);

                    string result = VigenereDecrypt(input_file, key, output_file, pswd);
                    cout << "Текст успешно дешифрован! Файл: " << result << endl;

                    break;
                }

                case 3:
                    return;

                default:
                    cout << "Неверный выбор! Пожалуйста, введите число от 1 до 3" << endl;
                    break;
            }
        }
        catch (const exception& e) {
            cerr << "Ошибка: " << e.what() << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}