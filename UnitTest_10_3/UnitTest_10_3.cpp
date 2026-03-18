#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab_10_3/Lab_10_3.cpp" 
#include <fstream>
#include <string>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

// Оголошуємо прототип функції із свого основного файлу, щоб тест її "бачив"
bool SearchPersonBySurname(const string& filename, const string& targetSurname);

namespace UnitTest103
{
    TEST_CLASS(UnitTest103)
    {
    public:

        // ТЕСТ 1: Людина з таким прізвищем дійсно є у файлі
        TEST_METHOD(TestPersonFound)
        {
            // 1. Підготовка: створюємо тимчасовий тестовий файл
            string testFile = "test_data.txt";
            ofstream fout(testFile);
            fout << "Шевченко Тарас Овен 9 3 1814\n";
            fout << "Бойко Михайло Діва 2 4 1965\n";
            fout.close();

            // 2. Дія: шукаємо прізвище "Шевченко"
            bool result = SearchPersonBySurname(testFile, "Шевченко");

            // 3. Перевірка: очікуємо, що функція поверне true
            Assert::IsTrue(result);
        }

        // ТЕСТ 2: Людини з таким прізвищем немає у файлі
        TEST_METHOD(TestPersonNotFound)
        {
            // 1. Підготовка: створюємо файл з іншими даними
            string testFile = "test_data.txt";
            ofstream fout(testFile);
            fout << "Шевченко Тарас Овен 9 3 1814\n";
            fout.close();

            // 2. Дія: шукаємо прізвище, якого там немає ("Ковбаса")
            bool result = SearchPersonBySurname(testFile, "Ковбаса");

            // 3. Перевірка: очікуємо, що функція поверне false
            Assert::IsFalse(result);
        }

        // ТЕСТ 3: Файлу взагалі не існує
        TEST_METHOD(TestFileNotFound)
        {
            // 1. Підготовка: вказуємо ім'я файлу, якого точно не існує
            string testFile = "non_existent_file.txt";

            // 2. Дія: пробуємо щось знайти
            bool result = SearchPersonBySurname(testFile, "Шевченко");

            // 3. Перевірка: очікуємо, що функція поверне false (бо файл не відкрився)
            Assert::IsFalse(result);
        }
    };
}