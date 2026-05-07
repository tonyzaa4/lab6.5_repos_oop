#include "pch.h"
#include "CppUnitTest.h"
#include <exception>
#include <string>

#include "../Lab_6.5/Lab_6.5.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace SetUnitTests
{
    TEST_CLASS(SetTests)
    {
    public:

        // 1. Тест додавання елементів та перевірки на унікальність
        TEST_METHOD(TestAdditionAndUniqueness)
        {
            Set<int> mySet;

            // Додаємо нові елементи
            mySet += 10;
            mySet += 20;

            Assert::IsTrue(mySet.contains(10));
            Assert::IsTrue(mySet.contains(20));
            Assert::IsFalse(mySet.contains(30)); // Цього елемента немає

            // Спроба додати дублікат
            mySet += 10;

            // Перевіряємо, що дублікат не додався (масив має мати лише 2 елементи: [0] і [1])
            Assert::AreEqual(10, mySet[0]);
            Assert::AreEqual(20, mySet[1]);

            // Звернення до 3-го елемента має викликати виняток, бо розмір залишився 2
            auto outOfBounds = [&] { int x = mySet[2]; };
            Assert::ExpectException<std::exception>(outOfBounds);
        }

        // 2. Тест видалення елементів
        TEST_METHOD(TestRemoval)
        {
            Set<int> mySet;
            mySet += 1;
            mySet += 2;
            mySet += 3;

            // Видаляємо елемент "2"
            mySet -= 2;

            Assert::IsFalse(mySet.contains(2)); // Має зникнути
            Assert::IsTrue(mySet.contains(1));  // Має залишитись
            Assert::IsTrue(mySet.contains(3));  // Має залишитись

            // Спроба видалити елемент, якого немає в множині
            auto removeNonExistent = [&] { mySet -= 99; };
            Assert::ExpectException<std::exception>(removeNonExistent);
        }

        // 3. Тест об'єднання двох множин (operator+)
        TEST_METHOD(TestUnion)
        {
            Set<int> set1, set2;
            set1 += 1;
            set1 += 2; // set1 = {1, 2}

            set2 += 2;
            set2 += 3; // set2 = {2, 3}

            // Об'єднуємо. Двійка повторюється, тому в результаті має бути лише одна
            Set<int> set3 = set1 + set2;

            Assert::IsTrue(set3.contains(1));
            Assert::IsTrue(set3.contains(2));
            Assert::IsTrue(set3.contains(3));

            // Перевіряємо, що розмір рівно 3 (індекс 3 має видати помилку)
            auto outOfBounds = [&] { int x = set3[3]; };
            Assert::ExpectException<std::exception>(outOfBounds);
        }

        // 4. Тест генерації винятків при неправильному індексі
        TEST_METHOD(TestExceptionsIndexing)
        {
            Set<double> mySet;
            mySet += 3.14;

            // Індекс < 0
            auto negativeIndex = [&] { double x = mySet[-1]; };
            Assert::ExpectException<std::exception>(negativeIndex);

            // Індекс >= size
            auto tooLargeIndex = [&] { double x = mySet[1]; };
            Assert::ExpectException<std::exception>(tooLargeIndex);
        }

        // 5. Тест роботи шаблону з іншим типом (std::string)
        TEST_METHOD(TestStringType)
        {
            Set<string> strSet;
            strSet += "Hello";
            strSet += "World";

            Assert::IsTrue(strSet.contains("Hello"));
            Assert::IsFalse(strSet.contains("C++"));

            strSet -= "Hello";
            Assert::IsFalse(strSet.contains("Hello"));
        }

        // 6. Тест оператора присвоєння та конструктора копіювання
        TEST_METHOD(TestCopyAndAssignment)
        {
            Set<int> original;
            original += 100;
            original += 200;

            // Тест конструктора копіювання
            Set<int> copied(original);
            Assert::IsTrue(copied.contains(100));

            // Тест оператора присвоєння
            Set<int> assigned;
            assigned = original;
            Assert::IsTrue(assigned.contains(200));

            // Перевірка глибокого копіювання: зміна копії не впливає на оригінал
            copied -= 100;
            Assert::IsFalse(copied.contains(100));
            Assert::IsTrue(original.contains(100)); // В оригіналі 100 має залишитись!
        }
    };
}