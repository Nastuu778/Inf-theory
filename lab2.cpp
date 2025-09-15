#include <iostream>
#include <vector>
#include <map>
#include <algorithm>
#include <cmath>
#include <iomanip>

using namespace std;

// Узел дерева Хаффмана
struct Node
{
    string symbol; // Изменили на string для хранения комбинаций
    double prob;
    Node *left;
    Node *right;

    Node(string s, double p) : symbol(s), prob(p), left(nullptr), right(nullptr) {}
    Node(double p, Node *l, Node *r) : symbol(""), prob(p), left(l), right(r) {}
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
    if (!node)
        return;

    if (!node->left && !node->right)
    {
        codes[node->symbol] = code;
        return;
    }

    generateCodes(node->left, code + "0", codes);
    generateCodes(node->right, code + "1", codes);
}

// Функция для освобождения памяти дерева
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
    double z1, z2;

    cout << "Введите вероятность для z1: ";
    cin >> z1;
    cout << "Введите вероятность для z2: ";
    cin >> z2;

    // Вычисление вероятностей для всех комбинаций
    vector<pair<string, double>> combinations = {
        {"z1z1z1", z1 * z1 * z1},
        {"z1z1z2", z1 * z1 * z2},
        {"z1z2z1", z1 * z2 * z1},
        {"z2z1z1", z2 * z1 * z1},
        {"z1z2z2", z1 * z2 * z2},
        {"z2z1z2", z2 * z1 * z2},
        {"z2z2z1", z2 * z2 * z1},
        {"z2z2z2", z2 * z2 * z2}};

    // Создаем начальные узлы
    vector<Node *> nodes;
    for (const auto &comb : combinations)
    {
        nodes.push_back(new Node(comb.first, comb.second));
    }

    // Построение дерева Хаффмана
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
    map<string, string> huffmanCodes;
    generateCodes(nodes[0], "", huffmanCodes);

    // Вывод результатов
    cout << "\nКоды Хаффмана для комбинаций из трех знаков:" << endl;
    cout << "============================================" << endl;

    for (const auto &comb : combinations)
    {
        cout << comb.first << " (вероятность: " << fixed << setprecision(3) << comb.second
             << ") -> " << huffmanCodes[comb.first] << endl;
    }

    // Вычисление статистики
    double avgLength = 0.0;
    double entropy = 0.0;

    for (const auto &comb : combinations)
    {
        double prob = comb.second;
        avgLength += prob * huffmanCodes[comb.first].length();
        if (prob > 0)
        {
            entropy -= prob * log2(prob);
        }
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