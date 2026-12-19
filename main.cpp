#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>
#include <chrono>
#include <limits>
#define NOMINMAX
#include <Windows.h>

using namespace std;

bool isLow(char c) { return c >= 'a' && c <= 'z'; }
bool isUp(char c) { return c >= 'A' && c <= 'Z'; }
bool isLetter(char c) { return isLow(c) || isUp(c); }
bool isDigit(char c) { return c >= '0' && c <= '9'; }
bool isAlnum(char c) { return isLetter(c) || isDigit(c); }
bool isSpace(char c) { return c == ' ' || c == '\t'; }

bool isPunct(char c) {
    return c == '.' || c == ',' || c == '!' || c == '?' ||
        c == ';' || c == ':' || c == '-';
}

char toUp(char c) { return isLow(c) ? char(c - 'a' + 'A') : c; }
char toLow(char c) { return isUp(c) ? char(c - 'A' + 'a') : c; }

string readText() {
    cout << "Каким способом ввести строку" << endl;
    cout << "1 - с клавиатуры; 2 - из файла" << endl;
    int choice;
    string str;
    cin >> choice;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (choice == 1) {
        cout << "Введите строку:" << endl;
        getline(cin, str);
    }
    else if (choice == 2) {
        cout << "Введите название файла (с расширением):" << endl;
        string file_name;
        getline(cin, file_name);
        ifstream file(file_name);
        if (file.is_open()) {
            getline(file, str);
            file.close();
        }
        else {
            cout << "Не удалось открыть файл!" << endl;
        }
    }
    else {
        cout << "Неверный способ ввода!" << endl;
    }
    return str;
}

string recollect(string str) {
    string result;
    int i = 0;

    while (i < (int)str.size()) {
        if (isSpace(str[i])) {
            if (result.size() > 0 && result[result.size() - 1] != ' ')
                result = result + ' ';
            i++;
        }
        else if (isPunct(str[i])) {
            int j = i;
            int dots = 0;
            while (j < (int)str.size() && isPunct(str[j])) {
                if (str[j] == '.') dots++;
                j++;
            }

            if (dots >= 3 && j - i == dots) {
                result = result + "...";
            }
            else {
                result = result + str[i];
            }
            i = j;
        }
        else {
            result = result + str[i];
            i++;
        }
    }

    while (result.size() > 0 && result[result.size() - 1] == ' ')
        result.pop_back();

    if (result.size() > 0 && result[result.size() - 1] == ' ')
        result.pop_back();

    // Удаляем пробел перед точкой.
    string fixed;
    for (int k = 0; k < (int)result.size(); k++) {
        if (result[k] == ' ' && k + 1 < (int)result.size() && result[k + 1] == '.')
            continue;
        fixed = fixed + result[k];
    }

    return fixed;
}

vector<string> getWords(string str) {
    vector<string> words;
    string word;

    for (int i = 0; i < (int)str.size(); i++) {
        if (isAlnum(str[i])) {
            word = word + str[i];
        }
        else if (word.size() > 0) {
            words.push_back(word);
            word = "";
        }
    }
    if (word.size() > 0)
        words.push_back(word);

    return words;
}

string fixRegister(string str) {
    vector<string> words = getWords(str);
    string result;
    int wordIndex = 0;

    for (int i = 0; i < (int)str.size(); i++) {
        if (isAlnum(str[i])) {
            if (i == 0 || !isAlnum(str[i - 1]))
                result = result + toUp(str[i]);
            else
                result = result + toLow(str[i]);
        }
        else {
            result = result + str[i];
        }
    }
    return result;
}


vector<string> removeDuplicates(vector<string> words) {
    vector<string> result;

    for (int i = 0; i < (int)words.size(); i++) {
        bool alreadyExists = false;

        for (int j = 0; j < (int)result.size(); j++) {
            if (words[i] == result[j]) {
                alreadyExists = true;
                break;
            }
        }

        if (!alreadyExists)
            result.push_back(words[i]);
    }

    return result;
}

void printWords(vector<string> words) {
    if (words.size() == 0) {
        cout << "Список пуст." << endl;
        return;
    }
    for (int i = 0; i < (int)words.size(); i++)
        cout << words[i] << " ";
    cout << endl;
}

bool hasLetter(string word) {
    for (int i = 0; i < (int)word.size(); i++)
        if (isLetter(word[i])) return true;
    return false;
}

bool hasDigit(string word) {
    for (int i = 0; i < (int)word.size(); i++)
        if (isDigit(word[i])) return true;
    return false;
}

bool hasSameLetters(string word) {
    for (int i = 0; i < (int)word.size(); i++) {
        if (isLetter(word[i])) {
            for (int j = i + 1; j < (int)word.size(); j++) {
                if (toLow(word[i]) == toLow(word[j]))
                    return true;
            }
        }
    }
    return false;
}

bool firstLetterAgain(string word) {
    if (word.size() < 2) return false;
    char first = toLow(word[0]);
    for (int i = 1; i < (int)word.size(); i++)
        if (toLow(word[i]) == first) return true;
    return false;
}

bool alphabetCompare(string a, string b) {
    int n = (int)a.size();
    if (b.size() < a.size()) n = (int)b.size();

    for (int i = 0; i < n; i++) {
        char x = toLow(a[i]);
        char y = toLow(b[i]);
        if (x != y) return x < y;
    }
    return a.size() < b.size();
}

void selectionTasks(vector<string> words) {
    cout << "\nСлова в обратном порядке:" << endl;
    for (int i = (int)words.size() - 1; i >= 0; i--)
        cout << words[i] << " ";
    cout << endl;

    vector<string> sorted = words;
    for (int i = 0; i < (int)sorted.size(); i++) {
        for (int j = 0; j + 1 < (int)sorted.size() - i; j++) {
            if (!alphabetCompare(sorted[j], sorted[j + 1])) {
                string temp = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = temp;
            }
        }
    }
    cout << "В алфавитном порядке:" << endl;
    printWords(sorted);

    cout << "Слова без цифр:" << endl;
    for (int i = 0; i < (int)words.size(); i++)
        if (!hasDigit(words[i])) cout << words[i] << " ";
    cout << endl;

    cout << "Слова с одинаковыми буквами:" << endl;
    for (int i = 0; i < (int)words.size(); i++)
        if (hasSameLetters(words[i])) cout << words[i] << " ";
    cout << endl;

    cout << "Слова, в которых первая буква встречается повторно:" << endl;
    for (int i = 0; i < (int)words.size(); i++)
        if (firstLetterAgain(words[i])) cout << words[i] << " ";
    cout << endl;

    cout << "Сначала слова только с буквами:" << endl;
    for (int i = 0; i < (int)words.size(); i++)
        if (hasLetter(words[i]) && !hasDigit(words[i])) cout << words[i] << " ";
    cout << endl << "Затем слова только с цифрами:" << endl;
    for (int i = 0; i < (int)words.size(); i++)
        if (!hasLetter(words[i]) && hasDigit(words[i])) cout << words[i] << " ";
    cout << endl << "Затем слова с буквами и цифрами:" << endl;
    for (int i = 0; i < (int)words.size(); i++)
        if (hasLetter(words[i]) && hasDigit(words[i])) cout << words[i] << " ";
    cout << endl;
}

void transformTasks(vector<string> words) {
    cout << "\nПервая буква каждого слова в верхнем регистре:" << endl;
    for (int i = 0; i < (int)words.size(); i++) {
        if (words[i].size() > 0) words[i][0] = toUp(words[i][0]);
        cout << words[i] << " ";
    }
    cout << endl;

    cout << "Количество символов в каждом слове:" << endl;
    for (int i = 0; i < (int)words.size(); i++)
        cout << words[i] << " - " << words[i].size() << endl;

    cout << "Введите набор символов, которые нужно удалить:" << endl;
    string removeChars;
    getline(cin, removeChars);
    cout << "Результат удаления:" << endl;
    for (int i = 0; i < (int)words.size(); i++) {
        string result;
        for (int j = 0; j < (int)words[i].size(); j++) {
            bool remove = false;
            for (int k = 0; k < (int)removeChars.size(); k++)
                if (words[i][j] == removeChars[k]) remove = true;
            if (!remove) result = result + words[i][j];
        }
        cout << result << " ";
    }
    cout << endl;

    cout << "Замена цифр буквами:" << endl;
    for (int i = 0; i < (int)words.size(); i++) {
        string result;
        for (int j = 0; j < (int)words[i].size(); j++) {
            if (isDigit(words[i][j]) && words[i][j] != '0')
                result = result + char('a' + words[i][j] - '1');
            else
                result = result + words[i][j];
        }
        cout << result << " ";
    }
    cout << endl;

    cout << "Перенос цифр в конец слов:" << endl;
    for (int i = 0; i < (int)words.size(); i++) {
        string letters, digits;
        for (int j = 0; j < (int)words[i].size(); j++) {
            if (isDigit(words[i][j])) digits = digits + words[i][j];
            else letters = letters + words[i][j];
        }
        cout << letters + digits << " ";
    }
    cout << endl;

    cout << "Слова вертикально:" << endl;
    for (int i = 0; i < (int)words.size(); i++) {
        for (int j = 0; j < (int)words[i].size(); j++)
            cout << words[i][j] << endl;
        cout << endl;
    }

    int columns = words.size() > 20 ? 3 : 2;
    int rows = ((int)words.size() + columns - 1) / columns;
    int width[3] = { 0, 0, 0 };
    for (int c = 0; c < columns; c++) {
        for (int r = 0; r < rows; r++) {
            int index = c * rows + r;
            if (index < (int)words.size() && (int)words[index].size() > width[c])
                width[c] = (int)words[index].size();
        }
    }

    cout << "Слова в " << columns << " колонки:" << endl;
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < columns; c++) {
            int index = c * rows + r;
            if (index < (int)words.size()) {
                int spaces = width[c] - (int)words[index].size();
                for (int s = 0; s < spaces; s++) cout << " ";
                cout << words[index] << "   ";
            }
        }
        cout << endl;
    }
}

vector<int> naiveSearch(string text, string pattern) {
    vector<int> positions;
    if (pattern.size() == 0 || pattern.size() > text.size()) return positions;

    for (int i = 0; i <= (int)text.size() - (int)pattern.size(); i++) {
        int j = 0;
        while (j < (int)pattern.size() && text[i + j] == pattern[j])
            j++;
        if (j == (int)pattern.size()) positions.push_back(i);
    }
    return positions;
}

vector<int> kmpSearch(string text, string pattern) {
    vector<int> positions;
    if (pattern.size() == 0 || pattern.size() > text.size()) return positions;

    vector<int> prefix(pattern.size(), 0);
    int j = 0;
    for (int i = 1; i < (int)pattern.size();) {
        if (pattern[i] == pattern[j]) {
            prefix[i] = j + 1;
            i++;
            j++;
        }
        else if (j > 0) {
            j = prefix[j - 1];
        }
        else {
            prefix[i] = 0;
            i++;
        }
    }

    int i = 0;
    j = 0;
    while (i < (int)text.size()) {
        if (text[i] == pattern[j]) {
            i++;
            j++;
            if (j == (int)pattern.size()) {
                positions.push_back(i - j);
                j = prefix[j - 1];
            }
        }
        else if (j > 0) {
            j = prefix[j - 1];
        }
        else {
            i++;
        }
    }
    return positions;
}

vector<int> boyerMooreSearch(string text, string pattern) {
    vector<int> positions;
    if (pattern.size() == 0 || pattern.size() > text.size()) return positions;

    int last[256];
    for (int i = 0; i < 256; i++) last[i] = -1;
    for (int i = 0; i < (int)pattern.size(); i++)
        last[(unsigned char)pattern[i]] = i;

    int shift = 0;
    while (shift <= (int)text.size() - (int)pattern.size()) {
        int j = (int)pattern.size() - 1;
        while (j >= 0 && pattern[j] == text[shift + j])
            j--;

        if (j < 0) {
            positions.push_back(shift);
            if (shift + pattern.size() < text.size())
                shift += (int)pattern.size() - last[(unsigned char)text[shift + pattern.size()]];
            else
                shift++;
        }
        else {
            int step = j - last[(unsigned char)text[shift + j]];
            if (step < 1) step = 1;
            shift += step;
        }
    }
    return positions;
}

void printPositions(vector<int> positions) {
    if (positions.size() == 0) {
        cout << "Вхождений не найдено";
    }
    else {
        for (int i = 0; i < (int)positions.size(); i++)
            cout << positions[i] << " ";
    }
    cout << endl;
}

void searchTasks(string text) {
    cout << "\nВведите подстроку для поиска:" << endl;
    string pattern;
    getline(cin, pattern);

    auto start = chrono::high_resolution_clock::now();
    vector<int> a = naiveSearch(text, pattern);
    auto finish = chrono::high_resolution_clock::now();
    double timeA = chrono::duration<double, micro>(finish - start).count();

    start = chrono::high_resolution_clock::now();
    vector<int> b = kmpSearch(text, pattern);
    finish = chrono::high_resolution_clock::now();
    double timeB = chrono::duration<double, micro>(finish - start).count();

    start = chrono::high_resolution_clock::now();
    vector<int> c = boyerMooreSearch(text, pattern);
    finish = chrono::high_resolution_clock::now();
    double timeC = chrono::duration<double, micro>(finish - start).count();

    cout << "Наивный поиск. Позиции: ";
    printPositions(a);
    cout << "Время: " << timeA << " мкс" << endl;

    cout << "КМП. Позиции: ";
    printPositions(b);
    cout << "Время: " << timeB << " мкс" << endl;

    cout << "Бойер-Мур. Позиции: ";
    printPositions(c);
    cout << "Время: " << timeC << " мкс" << endl;

    if (a == b && b == c)
        cout << "Результаты всех алгоритмов совпадают." << endl;
    else
        cout << "Результаты алгоритмов не совпадают." << endl;

    cout << "\nСравнение на текстах разной длины:" << endl;
    for (int multiplier = 1; multiplier <= 5; multiplier++) {
        string testText;
        for (int i = 0; i < multiplier; i++)
            testText = testText + text;

        start = chrono::high_resolution_clock::now();
        naiveSearch(testText, pattern);
        finish = chrono::high_resolution_clock::now();
        timeA = chrono::duration<double, micro>(finish - start).count();

        start = chrono::high_resolution_clock::now();
        kmpSearch(testText, pattern);
        finish = chrono::high_resolution_clock::now();
        timeB = chrono::duration<double, micro>(finish - start).count();

        start = chrono::high_resolution_clock::now();
        boyerMooreSearch(testText, pattern);
        finish = chrono::high_resolution_clock::now();
        timeC = chrono::duration<double, micro>(finish - start).count();

        cout << "Длина текста " << testText.size() << ": ";
        cout << "наивный = " << timeA << " мкс; ";
        cout << "КМП = " << timeB << " мкс; ";
        cout << "Бойер-Мур = " << timeC << " мкс" << endl;
    }
}

int main() {
    SetConsoleOutputCP(65001);
    string text = readText();
    text = recollect(text);
    text = fixRegister(text);

    vector<string> list_str = getWords(text);

    if (list_str.size() < 1 || list_str.size() > 50) {
        cout << "Количество слов должно быть от 1 до 50." << endl;
        return 0;
    }
    for (int i = 0; i < (int)list_str.size(); i++) {
        if (list_str[i].size() < 1 || list_str[i].size() > 10) {
            cout << "Длина каждого слова должна быть от 1 до 10 символов." << endl;
            return 0;
        }
    }

    cout << "\nОбработанная последовательность:" << endl;
    cout << text << endl;

    cout << "\nПоследовательность без дубликатов:" << endl;
    vector<string> uniqueWords = removeDuplicates(list_str);
    printWords(uniqueWords);

    selectionTasks(uniqueWords);
    transformTasks(uniqueWords);
    searchTasks(text);

    return 0;
}
