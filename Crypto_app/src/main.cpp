#include "../include/vigenere_menu.h"
#include "../include/bacon_menu.h"
#include "../include/permutation_menu.h"
#include <iostream>
#include <limits>
#include <vector>

using namespace std;

enum class Command {
    Vigenere,
    Bacon, 
    Permutation,
    Exit
};

void CommandChoice(const int input, Command& choice) {
    const vector<Command> commands = {Command::Vigenere, Command::Bacon, Command::Permutation};

    if (input == 0) {
        choice = Command::Exit;
    }
    else if (input >= 1 && input <= static_cast<int>(commands.size())) {
        choice = commands[input-1];
    }
}

int main() {
    cout << "--- Программа шифрования ---" << endl;
    cout << "1. Шифр Вижинера" << endl;
    cout << "2. Шифр Бекона" << endl;
    cout << "3. Одиночная перестановка по ключу" << endl;
    cout << "0. Выход" << endl;

    while (true) {
        try {
            cout << "Ваш выбор: ";
            int input {};
            cin >> input;

            Command choice;
            CommandChoice(input, choice);

            switch (choice){
                case Command::Vigenere: 
                    vigenere_ciph(); 
                    break;

                case Command::Bacon:
                    bacon_ciph();
                    break;
                    
                case Command::Permutation:
                    permutation_ciph();
                    break;
                
                case Command::Exit:
                    cout << "Выход из программы..." << endl;
                    return 0;
                
                default:
                    cout << "Неверный выбор! Попробуйте снова" << endl;
                    break;
            }
        }
        catch (const exception& e) {
            cerr << "Ошибка: " << e.what() << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
    return 0;
}