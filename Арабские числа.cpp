/********************************************************
 * Автор:     Иккерт А.С.                               *
 * Название:  Арабские числа                            *
 * Вариант:   7                                         *
 ********************************************************/

#include <iostream>
#include <string>
#include <map>
#include <vector>
#include <algorithm>

using namespace std;

// Функция для перевода из арабских цифр в римские
string arabicToRoman(int arabicNumber) {
    // Объявление переменных
    string romanResult;
    vector<pair<int, string>> romanNumerals;
    
    // Проверка диапазона
    if (arabicNumber <= 0 || arabicNumber > 3999) {
        return "Invalid number (must be 1-3999)";
    }
    
    // Инициализация таблицы соответствий
    romanNumerals = {
        {1000, "M"}, {900, "CM"}, {500, "D"}, {400, "CD"},
        {100, "C"}, {90, "XC"}, {50, "L"}, {40, "XL"},
        {10, "X"}, {9, "IX"}, {5, "V"}, {4, "IV"}, {1, "I"}
    };
    
    // Инициализация результата
    romanResult = "";
    
    // Вычисления
    for (const auto& numeralPair : romanNumerals) {
        while (arabicNumber >= numeralPair.first) {
            romanResult += numeralPair.second;
            arabicNumber -= numeralPair.first;
        }
    }
    
    return romanResult;
}

// Функция для перевода из римских цифр в арабские
int romanToArabic(const string& romanNumber) {
    // Объявление переменных
    map<char, int> romanValues;
    int arabicResult;
    int previousValue;
    int currentValue;
    char currentCharacter;
    
    // Инициализация таблицы значений
    romanValues = {
        {'I', 1}, {'V', 5}, {'X', 10}, {'L', 50},
        {'C', 100}, {'D', 500}, {'M', 1000}
    };
    
    // Инициализация переменных
    arabicResult = 0;
    previousValue = 0;
    
    // Вычисления
    for (int characterIndex = romanNumber.length() - 1; characterIndex >= 0; --characterIndex) {
        currentCharacter = toupper(romanNumber[characterIndex]);
        
        // Проверка допустимости символа
        if (romanValues.find(currentCharacter) == romanValues.end()) {
            return -1; // Недопустимый символ
        }
        
        currentValue = romanValues[currentCharacter];
        
        // Логика вычисления значения
        if (currentValue < previousValue) {
            arabicResult -= currentValue;
        } else {
            arabicResult += currentValue;
        }
        
        previousValue = currentValue;
    }
    
    // Проверка валидности римского числа
    string validationRoman;
    validationRoman = arabicToRoman(arabicResult);
    if (validationRoman != romanNumber) {
        return -1; // Некорректное римское число
    }
    
    return arabicResult;
}

int main() {
    // Объявление переменных
    int userChoice;
    int arabicInput;
    string romanInput;
    string romanOutput;
    int arabicOutput;
    
    // Ввод выбора пользователя
    cout << "Choose conversion type:\n" << "1. Arabic to Roman\n" << "2. Roman to Arabic\n" << "Enter your choice (1 or 2): ";
    cin >> userChoice;
    
    // Обработка выбора
    if (userChoice == 1) {
        // Ввод арабского числа
        cout << "Enter Arabic number (1-3999): ";
        cin >> arabicInput;
        
        // Вычисление результата
        romanOutput = arabicToRoman(arabicInput);
        
        // Вывод результата
        cout << "Roman numeral: " << romanOutput << endl;
        
    } else if (userChoice == 2) {
        // Ввод римского числа
        cout << "Enter Roman number: ";
        cin >> romanInput;
        
        // Вычисление результата
        arabicOutput = romanToArabic(romanInput);
        
        // Проверка и вывод результата
        if (arabicOutput == -1) {
            cout << "Invalid Roman numeral!" << endl;
        } else {
            cout << "Arabic number: " << arabicOutput << endl;
        }
        
    } else {
        cout << "Invalid choice!" << endl;
    }
    
    return 0;
}