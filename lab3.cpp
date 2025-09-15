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
void

removeNode(vector<Node *> &nodes, Node *target)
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

// генерации кодов Хаффмана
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
    // Предопределенные вероятности для 16 символов
    vector<pair<string, double>> combinations = {
        {"A", 0.25},
        {"B", 0.1},
        {"C", 0.1},
        {"D", 0.1},
        {"E", 0.1},
        {"F", 0.05},
        {"G", 0.05},
        {"H", 0.04},
        {"I", 0.04},
        {"J", 0.04},
        {"K", 0.04},
        {"L", 0.02},
        {"M", 0.02},
        {"N", 0.02},
        {"O", 0.02},
        {"P", 0.01}};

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
    cout << "\nКоды Хаффмана для 16 символов:" << endl;
    cout << "==============================" << endl;

    for (const auto &comb : combinations)
    {
        cout << comb.first << " (вероятность: " << fixed << setprecision(2) << comb.second
             << ") -> " << huffmanCodes[comb.first] << endl;
    }

    // Вычисление статистики
    double avgLength = 0.0;
    double entropy = 0.0;

    for (const auto &comb : combinations)
    {
        double prob = comb.second;
        avgLength += prob * huffmanCodes[comb.first].length();
        entropy -= prob * log2(prob);
    }

    double redundancy = (1 - entropy / log2(16)) * 100;

    cout << "\nСтатистика:" << endl;
    cout << "===========" << endl;
    cout << "Средняя длина кода: " << avgLength << endl;
    cout << "Энтропия: " << entropy << endl;
    cout << "Избыточность: " << redundancy << endl;

    // Освобождаем память
    deleteTree(nodes[0]);

    return 0;
}