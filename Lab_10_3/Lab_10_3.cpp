#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <Windows.h> 

using namespace std;

// Функція для визначення реальної довжини рядка 
int GetRealLength(const string& str) {
    int len = 0;
    for (char c : str) {
        // Рахуємо тільки початкові байти символів 
        if ((static_cast<unsigned char>(c) & 0xC0) != 0x80) {
            len++;
        }
    }
    return len;
}

// Допоміжна функція для виведення тексту рівно по центру колонки
void PrintCentered(string text, int width) {
    int realLen = GetRealLength(text);
    int pad = width - realLen;
    if (pad < 0) pad = 0;
    int padLeft = pad / 2;
    int padRight = pad - padLeft;
    cout << string(padLeft, ' ') << text << string(padRight, ' ');
}

// Функція для створення списку (перезаписує файл)
void CreateList(const string& filename) {
    ofstream fout(filename);
    if (!fout) {
        cout << "Помилка відкриття файлу для запису!\n";
        return;
    }
    char ch;
    string surname, name, zodiac;
    int d, m, y;
    do {
        cout << "Введіть прізвище: "; cin >> surname;
        cout << "Введіть ім'я: "; cin >> name;
        cout << "Введіть знак Зодіаку: "; cin >> zodiac;
        cout << "Введіть день, місяць та рік народження (через пробіл): "; cin >> d >> m >> y;

        // Записуємо у файл
        fout << surname << " " << name << " " << zodiac << " " << d << " " << m << " " << y << endl;

        cout << "Додати ще людину? (y/n): "; cin >> ch;
    } while (ch == 'y' || ch == 'Y');

    fout.close();
    cout << "Список успішно збережено.\n";
}

// Функція для додавання даних у кінець існуючого файлу
void AppendToList(const string& filename) {
    ofstream fout(filename, ios::app);
    if (!fout) {
        cout << "Помилка відкриття файлу для дозапису!\n";
        return;
    }
    string surname, name, zodiac;
    int d, m, y;

    cout << "Введіть прізвище: "; cin >> surname;
    cout << "Введіть ім'я: "; cin >> name;
    cout << "Введіть знак Зодіаку: "; cin >> zodiac;
    cout << "Введіть день, місяць та рік народження (через пробіл): "; cin >> d >> m >> y;

    fout << surname << " " << name << " " << zodiac << " " << d << " " << m << " " << y << endl;

    fout.close();
    cout << "Дані додано.\n";
}

// Функція для перегляду вмісту файлу
void ViewList(const string& filename) {
    ifstream fin(filename);
    if (!fin) {
        cout << "Файл не знайдено або він порожній!\n";
        return;
    }
    string surname, name, zodiac;
    int d, m, y;

    // Малюємо шапку таблиці 
    cout << "\n";
    cout << string(65, '-') << "\n";
    cout << "|";
    PrintCentered("Прізвище", 15); cout << "|";
    PrintCentered("Ім'я", 15); cout << "|";
    PrintCentered("Знак Зодіаку", 15); cout << "|";
    PrintCentered("Дата народж.", 15); cout << "|\n";
    cout << string(65, '-') << "\n";

    // Читаємо дані і виводимо по центру кожної колонки
    while (fin >> surname >> name >> zodiac >> d >> m >> y) {
        string dob = to_string(d) + "." + to_string(m) + "." + to_string(y);

        cout << "|";
        PrintCentered(surname, 15); cout << "|";
        PrintCentered(name, 15); cout << "|";
        PrintCentered(zodiac, 15); cout << "|";
        PrintCentered(dob, 15); cout << "|\n";
    }
    cout << string(65, '-') << "\n";
    fin.close();
}

// Функція пошуку людини за прізвищем
bool SearchPersonBySurname(const string& filename, const string& targetSurname) {
    ifstream fin(filename);
    if (!fin) {
        cout << "Помилка відкриття файлу для читання!\n";
        return false;
    }
    string surname, name, zodiac;
    int d, m, y;
    bool found = false;

    while (fin >> surname >> name >> zodiac >> d >> m >> y) {
        if (surname == targetSurname) {
            cout << "\nЗнайдено: " << surname << " " << name
                << "\nЗнак Зодіаку: " << zodiac
                << "\nДата народження: " << d << "." << m << "." << y << "\n";
            found = true;
        }
    }
    fin.close();
    return found;
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);


    string filename;
    cout << "Введіть ім'я файлу (наприклад, friends.txt): ";
    cin >> filename;

    int choice;
    do {
        cout << "\nМеню:\n"
            << "1. Створити новий список\n"
            << "2. Додати друга до списку\n"
            << "3. Переглянути весь список\n"
            << "4. Знайти друга за прізвищем\n"
            << "0. Вихід\n"
            << "Ваш вибір: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(32767, '\n');
            cout << "Помилка введення! Введіть число.\n";
            continue;
        }

        switch (choice) {
        case 1:
            CreateList(filename);
            break;
        case 2:
            AppendToList(filename);
            break;
        case 3:
            ViewList(filename);
            break;
        case 4: {
            string target;
            cout << "Введіть прізвище для пошуку: ";
            cin >> target;
            if (!SearchPersonBySurname(filename, target)) {
                cout << "Людину з таким прізвищем не знайдено.\n";
            }
            break;
        }
        case 0:
            cout << "Завершення роботи.\n";
            break;
        default:
            cout << "Невірний вибір! Спробуйте ще раз.\n";
        }
    } while (choice != 0);

    return 0;
}