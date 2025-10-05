#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <string>
#include <map>

using namespace std;

struct Symbol
{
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
    vector<double> probabilities = {0.18, 0.16, 0.12, 0.12, 0.10, 0.05, 0.05, 0.22};
    vector<Symbol> symbols;

    for (int i = 0; i < probabilities.size(); i++)
    {
        symbols.push_back({probabilities[i], "", i});
    }

    // Сортировка по убыванию вероятностей
    sort(symbols.begin(), symbols.end(), [](const Symbol &a, const Symbol &b)
         { return a.prob > b.prob; });

    // Построение кодов
    shannonFano(symbols, 0, symbols.size() - 1);

    // Вывод кодов
    cout << "Коды Шеннона-Фано:" << endl;
    for (const auto &s : symbols)
    {
        cout << "Вероятность: " << s.prob << " -> Код: " << s.code << endl;
    }

    // Расчёт энтропии, средней длины и избыточности
    double entropy = 0, avgLength = 0;
    for (const auto &s : symbols)
    {
        if (s.prob > 0)
        {
            entropy -= s.prob * log2(s.prob);
            avgLength += s.prob * s.code.length();
        }
    }

    double redundancy = (1 - entropy / log2(8)) * 100;

    cout << "\nРезультаты:" << endl;
    cout << "Энтропия: " << entropy << endl;
    cout << "Средняя длина кода: " << avgLength << endl;
    cout << "Избыточность: " << redundancy << endl;

    return 0;
}