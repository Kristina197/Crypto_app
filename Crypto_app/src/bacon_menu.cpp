#include "../include/bacon_menu.h"
#include "../include/bacon.h"
#include "../include/open_file.h"
#include <iostream>
#include <limits>
#include <vector>

using namespace std;

enum class Command {
    Encrypt,
    Decrypt,
    Back,
    Exit
};

enum class Format {
    Text,
    Fail,
    Exit
};

void CommandChoiceBacon(const int input, Command& choice) {
    const vector<Command> commands = {Command::Encrypt, Command::Decrypt, Command::Back};

    if (input == 0) {
        choice = Command::Exit;
    }
    else if (input >= 1 && input <= static_cast<int>(commands.size())) {
        choice = commands[input-1];
    }
    else {
        cout << "Введено некорректное значение!" << endl;
        choice = Command::Exit;
    }
}

void bacon_ciph() {
    while (true){
        try{
            cout << "--- Шифр Бекона ---" << endl;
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

            Command choice;
            CommandChoiceBacon(input, choice);

            switch (choice) {
                case Command::Encrypt:{
                    cout << "--- Шифрование шифром Бекона ---" << endl;
                    cout << "1. Зашифровать текст" << endl;
                    cout << "2. Зашифровать файл" << endl;
                    cout << "Ваш выбор: ";

                    int encrypt_choice;
                    cin >> encrypt_choice;

                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "Неверный выбор! Пожалуйста, введите число от 1 до 2" << endl;
                        continue;
                    }

                    cin.ignore(numeric_limits<streamsize>::max(), '\n');

                    if (encrypt_choice == 1){
                        cout << "Введите текст, который хотите зашифровать: ";
                        string text;
                        getline(cin, text);

                        cout << "Введите имя файла, в котором будет храниться зашифрованный текст: ";
                        string file_name;
                        getline(cin, file_name);

                        cout << "Придумайте пароль для доступа к дешифрованию (обязательно его запомните!): ";
                        string pswd;
                        getline(cin, pswd);

                        string result = BaconEncrypt(text, file_name, pswd);
                        cout << "Текст успешно зашифрован! Файл: " << result << endl;
                    }
                    else if (encrypt_choice == 2) {
                        string text = OpenFile();

                        cout << "Введите имя файла, в котором будет храниться зашифрованный текст: ";
                        string file_name;
                        getline(cin, file_name);

                        cout << "Придумайте пароль для доступа к дешифрованию (обязательно его запомните!): ";
                        string pswd;
                        getline(cin, pswd);

                        string result = BaconEncrypt(text, file_name, pswd);
                        cout << "Текст успешно зашифрован! Файл: " << result << endl;
                    }
                    else {
                        cout << "Неверный выбор!" << endl;
                    }
                    break;
                }
                    
                case Command::Decrypt:{
                    cout << "--- Дешифрование шифра Бекона ---" << endl;
                    cout << "Введите имя файла, который хотите дешифровать: ";
                    string input_file;
                    getline(cin, input_file);

                    cout << "Введите имя файла, в котором будет храниться дешифрованный текст: ";
                    string output_file;
                    getline(cin, output_file);

                    cout << "Введите пароль для доступа к дешифрованию: ";
                    string pswd;
                    getline(cin, pswd);

                    string result = BaconDecrypt(input_file, output_file, pswd);
                    cout << "Текст успешно дешифрован! Файл: " << result << endl;
                    break;
                }

                case Command::Back:
                    return;

                case Command::Exit:
                    cout << "Выход..." << endl;
                    return;

                default:
                    cout << "Неверный выбор!" << endl;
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