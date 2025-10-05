#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <string>
#include <map>

using namespace std;

struct Symbol
{
    string name;
    double prob;
    string code;
    int index;
};

// Рекурсивная функция построения кодов Шеннона-Фано
void shannonFano(vector<Symbol> &symbols, int start, int end)
{
    if (start >= end)
        return;

    // Разделение массива на две группы
    double total = 0;
    for (int i = start; i <= end; i++)
        total += symbols[i].prob;

    double half = 0;
    int split = start;
    double minDiff = total;

    for (int i = start; i <= end; i++)
    {
        half += symbols[i].prob;
        double diff = abs(total - 2 * half);
        if (diff < minDiff)
        {
            minDiff = diff;
            split = i;
        }
    }

    // Присвоение кодов
    for (int i = start; i <= split; i++)
        symbols[i].code += "1";
    for (int i = split + 1; i <= end; i++)
        symbols[i].code += "0";

    // Рекурсивные вызовы для подгрупп
    shannonFano(symbols, start, split);
    shannonFano(symbols, split + 1, end);
}

int main()
{
    double z1 = 0.8;
    double z2 = 0.2;

    vector<Symbol> combinations = {
        {"z1z1z1", z1 * z1 * z1, "", 0},
        {"z1z1z2", z1 * z1 * z2, "", 1},
        {"z1z2z1", z1 * z2 * z1, "", 2},
        {"z2z1z1", z2 * z1 * z1, "", 3},
        {"z1z2z2", z1 * z2 * z2, "", 4},
        {"z2z1z2", z2 * z1 * z2, "", 5},
        {"z2z2z1", z2 * z2 * z1, "", 6},
        {"z2z2z2", z2 * z2 * z2, "", 7}};

    // Сортировка по убыванию вероятностей
    sort(combinations.begin(), combinations.end(), [](const Symbol &a, const Symbol &b)
         { return a.prob > b.prob; });

    // Построение кодов
    shannonFano(combinations, 0, combinations.size() - 1);

    // Вывод кодов
    cout << "Коды Шеннона-Фано для комбинаций из трех символов:" << endl;
    cout << "z1 = " << z1 << ", z2 = " << z2 << endl
         << endl;

    for (const auto &s : combinations)
    {
        cout << "Комбинация: " << s.name << " (вероятность: " << s.prob << ") -> Код: " << s.code << endl;
    }

    // Расчёт энтропии, средней длины и избыточности
    double entropy = 0, avgLength = 0;
    for (const auto &s : combinations)
    {
        if (s.prob > 0)
        {
            entropy -= s.prob * log2(s.prob);
            avgLength += s.prob * s.code.length();
        }
    }

    // Проверяем сумму вероятностей
    double totalProb = 0;
    for (const auto &s : combinations)
    {
        totalProb += s.prob;
    }
    cout << "\nСумма вероятностей: " << totalProb << endl;

    double redundancy = (1 - entropy / log2(8)) * 100;

    cout << "\nРезультаты:" << endl;
    cout << "Энтропия: " << entropy << endl;
    cout << "Средняя длина кода: " << avgLength << endl;
    cout << "Избыточность: " << redundancy << endl;

    return 0;
}