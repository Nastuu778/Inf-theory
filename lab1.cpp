#include <iostream>
#include <vector>
#include <map>
#include <algorithm>
#include <cmath>

using namespace std;

struct Node
{
    string symbol;
    double prob;
    Node *left;
    Node *right;

    Node(string s, double p) : symbol(s), prob(p), left(nullptr), right(nullptr) {} // для внешних узлов
    Node(double p, Node *l, Node *r) : symbol("\0"), prob(p), left(l), right(r) {}  // для внутренних узлов
};

// Функция для поиска двух узлов с наименьшими вероятностями
void findTwoMinNodes(vector<Node *> &nodes, Node *&min1, Node *&min2)
{
    min1 = nullptr;
    min2 = nullptr;

    for (int i = 0; i < nodes.size(); i++)
    {
        Node *node = nodes[i];
        if (!min1 || node->prob < min1->prob)
        {
            min2 = min1;
            min1 = node;
        }
        else if (!min2 || node->prob < min2->prob)
        {
            min2 = node;
        }
    }
}

// Функция для удаления узла из вектора
void removeNode(vector<Node *> &nodes, Node *target)
{
    for (vector<Node *>::iterator it = nodes.begin(); it != nodes.end(); ++it)
    {
        if (*it == target)
        {
            nodes.erase(it);
            break;
        }
    }
}

// Функция для генерации кодов Хаффмана
void generateCodes(Node *node, string code, map<string, string> &codes)
{
    if (!node)  // Проверяет является ли текущий узел пустым
        return; // подъем на уровень выше

    if (!node->left && !node->right) // Проверяет является ли узел листом
    {
        codes[node->symbol] = code; // сохраняем полученный код для символа и возвращаемся
        return;
    }

    generateCodes(node->left, code + "0", codes);  // Спуск влево
    generateCodes(node->right, code + "1", codes); // Спуск вправо
}

// для освобождения памяти
void deleteTree(Node *node)
{
    if (!node)
        return;
    deleteTree(node->left);
    deleteTree(node->right);
    delete node;
}

int main()
{
    vector<pair<string, double>> letters;
    string symbols[] = {"Z1", "Z2", "Z3", "Z4", "Z5", "Z6", "Z7", "Z8"};

    cout << "Введите вероятности для 8 букв (A-H):" << endl;

    for (int i = 0; i < 8; i++)
    {
        double prob;
        cout << "Вероятность для " << symbols[i] << ": ";
        cin >> prob;
        letters.push_back({symbols[i], prob});
    }

    // Создаем начальные узлы
    vector<Node *> nodes;
    for (int i = 0; i < letters.size(); i++)
    {
        string symbol = letters[i].first;
        double prob = letters[i].second;
        nodes.push_back(new Node(symbol, prob));
    }

    while (nodes.size() > 1)
    {

        Node *min1 = nullptr;
        Node *min2 = nullptr;
        findTwoMinNodes(nodes, min1, min2);

        double newProb = min1->prob + min2->prob;
        Node *newNode = new Node(newProb, min1, min2);

        removeNode(nodes, min1);
        removeNode(nodes, min2);
        nodes.push_back(newNode);
    }

    // Генерация кодов
    map<string, string> huffmanCodes; // ключ-значение
    generateCodes(nodes[0], "", huffmanCodes);

    // Вывод результатов
    cout << "\nКоды Хаффмана:" << endl;
    cout << "==============" << endl;

    for (int i = 0; i < letters.size(); i++)
    {
        string symbol = letters[i].first;
        double prob = letters[i].second;
        cout << symbol << " (вероятность: " << prob
             << ") -> " << huffmanCodes[symbol] << endl;
    }

    double avgLength = 0.0;
    double entropy = 0.0;

    for (int i = 0; i < letters.size(); i++)
    {
        string symbol = letters[i].first;
        double prob = letters[i].second;

        avgLength += prob * huffmanCodes[symbol].length();
        entropy -= prob * log2(prob);
    }

    double redundancy = (1 - entropy / log2(8)) * 100;

    cout << "\nСтатистика:" << endl;
    cout << "===========" << endl;
    cout << "Средняя длина кода: " << avgLength << endl;
    cout << "Энтропия: " << entropy << endl;
    cout << "Избыточность: " << redundancy << endl;

    // Освобождаем память
    deleteTree(nodes[0]);

    return 0;
}