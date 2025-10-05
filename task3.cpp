#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <vector>
#include <cmath>
#include <algorithm>
#include <iomanip>

using namespace std;

// Функция для вычисления энтропии и избыточности
void calculateEntropy(const map<string, int> &blocks, int totalBlocks, int alphabetSize, int blockSize)
{
    double entropy = 0.0;

    cout << "Блоки длиной " << blockSize << ":" << endl;
    cout << "Всего блоков: " << totalBlocks << endl;
    cout << "Уникальных блоков: " << blocks.size() << endl;
    cout << "----------------------------------------" << endl;

    // Выводим все блоки и их вероятности
    for (const auto &pair : blocks)
    {
        double probability = static_cast<double>(pair.second) / totalBlocks;
        cout << "Блок '" << pair.first << "': частота " << pair.second
             << ", вероятность " << fixed << setprecision(4) << probability << endl;
        entropy -= probability * log2(probability);
    }

    double maxEntropy = blockSize * log2(alphabetSize);
    double redundancy = (maxEntropy > 0) ? 1 - entropy / maxEntropy : 0;

    cout << "----------------------------------------" << endl;
    cout << "Энтропия: " << fixed << setprecision(4) << entropy << " бит" << endl;
    cout << "Максимальная энтропия: " << fixed << setprecision(4) << maxEntropy << " бит" << endl;
    cout << "Избыточность: " << fixed << setprecision(4) << redundancy << endl;
    cout << "========================================" << endl
         << endl;
}

int main()
{
    // Создание файла с текстом
    ofstream outFile("text.txt");
    outFile << "You, so sweety!";
    outFile.close();

    // Чтение файла
    ifstream inFile("text.txt");
    string text;
    getline(inFile, text, '\0');
    inFile.close();

    cout << "Исходный текст: " << text << endl;
    cout << "Длина текста: " << text.length() << " символов" << endl
         << endl;

    // Определение алфавита
    string alphabet;
    for (char c : text)
    {
        if (find(alphabet.begin(), alphabet.end(), c) == alphabet.end())
        {
            alphabet += c;
        }
    }
    int alphabetSize = alphabet.size();

    cout << "Используемый алфавит: ";
    for (char c : alphabet)
    {
        cout << "'" << c << "' ";
    }
    cout << "\nРазмер алфавита: " << alphabetSize << endl
         << endl;

    // Анализ для разных длин блоков
    for (int blockLen = 1; blockLen <= 5; ++blockLen)
    {
        map<string, int> blocks;
        int totalBlocks = 0;

        // Разбиение на блоки (непересекающиеся)
        for (size_t i = 0; i <= text.size() - blockLen; i += blockLen)
        {
            string block = text.substr(i, blockLen);
            blocks[block]++;
            totalBlocks++;
        }

        // Если остались символы, добавляем последний неполный блок
        size_t remainder = text.size() % blockLen;
        if (remainder > 0 && totalBlocks > 0)
        {
            string lastBlock = text.substr(text.size() - remainder, remainder);
            // Дополняем последний блок до нужной длины (если нужно)
            while (lastBlock.length() < blockLen)
            {
                lastBlock += ' ';
            }
            blocks[lastBlock]++;
            totalBlocks++;
        }

        calculateEntropy(blocks, totalBlocks, alphabetSize, blockLen);
    }

    return 0;
}