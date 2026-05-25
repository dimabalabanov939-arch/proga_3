#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <cctype>
#include <cstring>
#include <set>
#include <stdexcept>
#include <windows.h>
using namespace std;
void CheckCin()
{
    if (cin.fail())
    {
        cout << "Input error! Please enter a number." << endl;
        cin.clear();
        cin.ignore(10000000, '\n');
    }
}
bool isEnglishVowel(char c) {
    c = tolower(c);
    return (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u' || c == 'y');
}
void validateString(const string& text) {
    for (int i = 0; i < text.length(); i++) {
        char c = text[i];

        // Разрешенные разделители
        if (c == ' ' || c == ',') {
            continue;
        }

        // Проверка на латинские буквы
        bool isLatin = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');

        if (!isLatin) {
            throw runtime_error("Недопустимый символ: " + string(1, c) +
                ". Разрешены только латинские буквы, пробелы и запятые.");
        }
    }
}
void splitIntoWords(const string& text, string words[], int& wordCount) {
    wordCount = 0;
    string currentWord;

    for (int i = 0; i <= text.length(); i++) {
        char c = text[i];

        // Конец строки или разделитель
        if (i == text.length() || c == ' ' || c == ',') {
            if (!currentWord.empty()) {
                words[wordCount] = currentWord;
                wordCount++;
                currentWord = "";
            }
        }
        else {
            currentWord += c;
        }
    }
}
void saveToFile(const string& originalText, string words[], int wordCount,
    int evenWordCount, string evenWords[],
    string longestWord, int longestWordIndex,
    int uniqueWordCount) {

    string filename;
    cout << "\nСохранить результаты в файл? (y/n): ";
    char answer;
    cin >> answer;

    if (answer != 'y' && answer != 'Y') {
        return;
    }

    cout << "Введите имя файла: ";
    cin.ignore();
    getline(cin, filename);

    ofstream file(filename);
    if (!file.is_open()) {
        throw runtime_error("Не удалось создать файл: " + filename);
    }

    file << "========================================\n";
    file << "Лабораторная работа - Вариант 1\n";
    file << "========================================\n\n";

    // Исходные данные
    file << "=== ИСХОДНЫЕ ДАННЫЕ ===\n";
    file << "Строка: " << originalText << "\n\n";

    file << "=== СПИСОК ВСЕХ СЛОВ ===\n";
    for (int i = 0; i < wordCount; i++) {
        file << i + 1 << ". " << words[i] << "\n";
    }
    file << "\n";

    // Задание а): четные слова
    file << "--- Задание а): Четные слова ---\n";
    file << "Количество слов в строке: " << wordCount << "\n";
    if (evenWordCount == 0) {
        file << "Нет четных слов (нужно минимум 2 слова)\n";
    }
    else {
        file << "Четные слова (2-е, 4-е, 6-е...):\n";
        for (int i = 0; i < evenWordCount; i++) {
            file << evenWords[i] << "\n";
        }
    }
    file << "\n";

    // Задание б): самое длинное слово
    file << "--- Задание б): Самое длинное слово ---\n";
    if (longestWord.empty()) {
        file << "Нет слов в строке\n";
    }
    else {
        file << "Самое длинное слово: \"" << longestWord << "\"\n";
        file << "Порядковый номер: " << longestWordIndex << "\n";
        file << "Длина: " << longestWord.length() << " символов\n";
    }
    file << "\n";

    // Задание в): количество разных слов
    file << "--- Задание в): Количество разных слов ---\n";
    file << "Количество уникальных слов: " << uniqueWordCount << "\n";

    file.close();
    cout << "Результаты сохранены в файл: " << filename << endl;
}
bool isInteger(const string& str) {
    if (str.empty()) return false;

    int start = 0;

    // Проверка на знак минус
    if (str[0] == '-') {
        start = 1;
        if (str.length() == 1) return false; // Только минус
    }

    // Проверка всех символов
    for (int i = start; i < str.length(); i++) {
        if (!isdigit(str[i])) {
            return false;
        }
    }

    return true;
}
void task1() {
    cout << "\n=== ЗАДАНИЕ 1 ===\n";
    cout << "Проверка, является ли строка целым числом\n\n";

    string input;
    cout << "Введите строку: ";
    cin.ignore();
    getline(cin, input);

    try {
        // Проверка на пустую строку
        if (input.empty()) {
            throw runtime_error("Строка пуста");
        }

        int start = 0;

        // Проверка на знак минус
        if (input[0] == '-') {
            start = 1;
            if (input.length() == 1) {
                throw runtime_error("Строка содержит только знак минус");
            }
        }

        // Проверка всех символов
        for (int i = start; i < input.length(); i++) {
            if (!isdigit(input[i])) {
                throw runtime_error("Строка содержит недопустимый символ: '" +
                    string(1, input[i]) + "'");
            }
        }

        // Если все проверки пройдены
        cout << "Результат: Строка \"" << input << "\" является целым числом" << endl;
    }
    catch (const exception& e) {
        cout << "\n! ОШИБКА: " << e.what() << " !\n";
        cout << "Результат: Строка \"" << input << "\" НЕ является целым числом" << endl;
    }
}
void task2a(string words[], int wordCount) {
    cout << "\n--- Задание а): Четные слова ---\n";
    cout << "Количество слов в строке: " << wordCount << endl;

    if (wordCount < 2) {
        cout << "Нет четных слов (нужно минимум 2 слова)" << endl;
        return;
    }

    cout << "Четные слова (2-е, 4-е, 6-е...):" << endl;
    int evenIndex = 0;
    string evenWords[100];
    int evenCount = 0;

    for (int i = 1; i < wordCount; i += 2) { // i=1 - второе слово (индекс 1)
        cout << "  " << i + 1 << "-е слово: " << words[i] << endl;
        evenWords[evenCount++] = words[i];
    }
}
void task2b(string words[], int wordCount) {
    cout << "\n--- Задание б): Самое длинное слово ---\n";

    if (wordCount == 0) {
        cout << "Нет слов в строке" << endl;
        return;
    }

    int longestIndex = 0;
    int maxLength = words[0].length();

    for (int i = 1; i < wordCount; i++) {
        if (words[i].length() > maxLength) {
            maxLength = words[i].length();
            longestIndex = i;
        }
    }

    cout << "Самое длинное слово: \"" << words[longestIndex] << "\"" << endl;
    cout << "Порядковый номер: " << longestIndex + 1 << endl;
    cout << "Длина: " << maxLength << " символов" << endl;
}
void task2c(string words[], int wordCount) {
    cout << "\n--- Задание в): Количество разных слов ---\n";

    if (wordCount == 0) {
        cout << "Нет слов в строке" << endl;
        return;
    }

    set<string> uniqueWords;
    for (int i = 0; i < wordCount; i++) {
        uniqueWords.insert(words[i]);
    }

    cout << "Количество уникальных слов: " << uniqueWords.size() << endl;

    if (uniqueWords.size() < wordCount) {
        cout << "Повторяющиеся слова были удалены из подсчета" << endl;
    }
}
void processWithString(const string& input, string words[], int& wordCount) {
    wordCount = 0;
    string currentWord;

    for (int i = 0; i <= input.length(); i++) {
        char c = input[i];

        if (i == input.length() || c == ' ' || c == ',') {
            if (!currentWord.empty()) {
                words[wordCount] = currentWord;
                wordCount++;
                currentWord = "";
            }
        }
        else {
            currentWord += c;
        }
    }
}
void processWithCStyle(const string& input, string words[], int& wordCount) {
    char* str = new char[input.length() + 1];
    for (int i = 0; i < input.length(); i++) {
        str[i] = input[i];
    }
    str[input.length()] = '\0';

    wordCount = 0;
    char* token = strtok(str, " ,");

    while (token != NULL && wordCount < 100) {
        words[wordCount] = string(token);
        wordCount++;
        token = strtok(NULL, " ,");
    }

    delete[] str;
}
void task2() {
    cout << "\n=== ЗАДАНИЕ 2 ===\n";
    cout << "Анализ строки (слова разделены пробелами и запятыми)\n\n";

    string input;
    int inputMethod;

    cout << "Выберите способ ввода:\n";
    cout << "1 - с клавиатуры\n";
    cout << "2 - из файла\n";
    cout << "Ваш выбор: ";
    cin >> inputMethod;

    if (inputMethod == 1) {
        cout << "Введите строку (слова разделены пробелами и запятыми): ";
        cin.ignore();
        getline(cin, input);
    }
    else if (inputMethod == 2) {
        string filename;
        cout << "Введите имя файла: ";
        cin.ignore();
        getline(cin, filename);

        ifstream file(filename);
        if (!file.is_open()) {
            throw runtime_error("Не удалось открыть файл: " + filename);
        }

        getline(file, input);
        file.close();

        if (input.empty()) {
            throw runtime_error("Файл пуст");
        }

        cout << "\nПрочитано из файла: " << input << endl;
    }
    else {
        throw runtime_error("Неверный выбор способа ввода");
    }

    // Проверка на допустимые символы
    validateString(input);

    // Выбор способа работы со строками
    int stringChoice;
    cout << "\nВыберите способ работы со строками:\n";
    cout << "1 - std::string (класс string)\n";
    cout << "2 - C-стиль (массивы char)\n";
    cout << "Ваш выбор: ";
    cin >> stringChoice;

    string words[100];
    int wordCount = 0;

    if (stringChoice == 1) {
        processWithString(input, words, wordCount);
        cout << "\n--- Использован std::string ---\n";
    }
    else if (stringChoice == 2) {
        processWithCStyle(input, words, wordCount);
        cout << "\n--- Использован C-стиль (char массивы) ---\n";
    }
    else {
        throw runtime_error("Неверный выбор способа работы со строками");
    }

    if (wordCount == 0) {
        throw runtime_error("Строка не содержит слов");
    }

    cout << "\nИсходная строка: " << input << endl;
    cout << "========================================\n";

    // Собираем четные слова для сохранения
    string evenWords[100];
    int evenCount = 0;
    for (int i = 1; i < wordCount; i += 2) {
        evenWords[evenCount++] = words[i];
    }

    // Находим самое длинное слово
    int longestIndex = 0;
    int maxLength = words[0].length();
    for (int i = 1; i < wordCount; i++) {
        if (words[i].length() > maxLength) {
            maxLength = words[i].length();
            longestIndex = i;
        }
    }

    // Вычисляем количество уникальных слов
    set<string> uniqueWords;
    for (int i = 0; i < wordCount; i++) {
        uniqueWords.insert(words[i]);
    }

    // Выполнение заданий
    task2a(words, wordCount);
    task2b(words, wordCount);
    task2c(words, wordCount);

    // Сохранение в файл
    saveToFile(input, words, wordCount, evenCount, evenWords,
        words[longestIndex], longestIndex + 1, uniqueWords.size());
}
void task3() {
    cout << "\n=== ЗАДАНИЕ 3 ===\n";
    cout << "Вывод слов, начинающихся с гласных букв (a, o, e, i, u, y)\n\n";

    string filename;
    cout << "Введите имя файла: ";
    cin.ignore();
    getline(cin, filename);

    ifstream file(filename);
    if (!file.is_open()) {
        throw runtime_error("Не удалось открыть файл: " + filename);
    }

    string text;
    string line;
    while (getline(file, line)) {
        if (!text.empty()) {
            text += " ";
        }
        text += line;
    }
    file.close();

    if (text.empty()) {
        throw runtime_error("Файл пуст");
    }

    cout << "\nТекст из файла:\n" << text << endl;

    // Ограничение на количество слов
    int limit;
    cout << "\nВведите ограничение на количество слов в тексте: ";
    cin >> limit;

    // Подсчет слов
    int wordCount = 0;
    bool inWord = false;
    for (int i = 0; i < text.length(); i++) {
        if (isalpha(text[i])) {
            if (!inWord) {
                wordCount++;
                inWord = true;
            }
        }
        else {
            inWord = false;
        }
    }

    cout << "Количество слов в тексте: " << wordCount << endl;

    if (wordCount > limit) {
        throw runtime_error("Ошибка: текст превышает ограничение! " +
            to_string(wordCount) + " слов > " + to_string(limit));
    }

    // Поиск слов, начинающихся с гласных
    string result[100];
    int resultCount = 0;
    string currentWord;

    for (int i = 0; i <= text.length(); i++) {
        char c = text[i];

        if (i == text.length() || !isalpha(c)) {
            if (!currentWord.empty()) {
                if (isEnglishVowel(currentWord[0])) {
                    result[resultCount] = currentWord;
                    resultCount++;
                }
                currentWord = "";
            }
        }
        else {
            currentWord += c;
        }
    }

    cout << "\n--- Результат ---\n";
    if (resultCount == 0) {
        cout << "Нет слов, начинающихся с гласных букв (a, o, e, i, u, y)" << endl;
    }
    else {
        cout << "Найдено " << resultCount << " слов, начинающихся с гласных:\n";
        for (int i = 0; i < resultCount; i++) {
            cout << "  " << result[i] << endl;
        }
    }
}
int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int choice;

    while (true) {
        cout << "\n========================================\n";
        cout << "Лабораторная работа - Вариант 1\n";
        cout << "========================================\n";
        cout << "1. Задание 1 (Проверка на целое число)\n";
        cout << "2. Задание 2 (Анализ строки со словами)\n";
        cout << "3. Задание 3 (Слова на гласные из файла)\n";
        cout << "0. Выход из программы\n";
        cout << "Ваш выбор: ";
        cin >> choice;
        if (cin.fail())
        {
            cout << "Input error! Please enter a number." << endl;
            cin.clear();
            cin.ignore(10000000, '\n');
        }
        

        try {
            switch (choice) {
            case 1:
                task1();
                break;
            case 2:
                task2();
                break;
            case 3:
                task3();
                break;
            case 0:
                cout << "До свидания!\n";
                exit(0);
                break;
            default:
                cout << "Неверный выбор! Попробуйте снова.\n";
            }
        }
        catch (const exception& e) {
            cout << "\nОШИБКА: " << e.what() << endl;
            cout << "Программа продолжает работу.\n";
        }
    }

    return 0;
}