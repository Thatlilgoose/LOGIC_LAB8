#include <chrono>
#include <iomanip>
#include <iostream>
#include <limits>
#include <queue>
#include <random>
#include <stdexcept>
#include <vector>

using namespace std;

using Matrix = vector<vector<int>>;
using AdjacencyList = vector<vector<int>>;

class ListQueue {
private:
    struct Node {
        int value;
        Node* next;
    };

    Node* head = nullptr;
    Node* tail = nullptr;

public:
    // Конструктор очереди на списке
    ListQueue() = default;

    // Деструктор очереди на списке
    ~ListQueue() {
        while (!empty()) {
            pop();
        }
    }

    // Проверка очереди на пустоту
    bool empty() const {
        return head == nullptr;
    }

    // Добавление элемента в очередь
    void push(int value) {
        Node* node = new Node{value, nullptr};
        if (tail == nullptr) {
            head = tail = node;
        } else {
            tail->next = node;
            tail = node;
        }
    }

    // Извлечение элемента из очереди
    int pop() {
        if (empty()) {
            throw out_of_range("Очередь пуста");
        }
        Node* node = head;
        int value = node->value;
        head = head->next;
        if (head == nullptr) {
            tail = nullptr;
        }
        delete node;
        return value;
    }
};

// Генератор матрицы смежности
Matrix generateMatrix(int size, double probability, mt19937& generator) {
    Matrix graph(size, vector<int>(size, 0));
    bernoulli_distribution edge(probability);
    for (int i = 0; i < size; ++i) {
        for (int j = i + 1; j < size; ++j) {
            if (edge(generator)) {
                graph[i][j] = graph[j][i] = 1;
            }
        }
    }
    return graph;
}

// Вывод матрицы смежности
void printMatrix(const Matrix& graph) {
    for (const auto& row : graph) {
        for (int value : row) {
            cout << value << ' ';
        }
        cout << '\n';
    }
}

// Преобразование матрицы в списки смежности
AdjacencyList makeAdjacencyList(const Matrix& graph) {
    AdjacencyList list(graph.size());
    for (int i = 0; i < static_cast<int>(graph.size()); ++i) {
        for (int j = 0; j < static_cast<int>(graph.size()); ++j) {
            if (graph[i][j] != 0) {
                list[i].push_back(j);
            }
        }
    }
    return list;
}

// Обход матрицы в ширину стандартной очередью
vector<int> bfsMatrix(const Matrix& graph) {
    const int size = static_cast<int>(graph.size());
    vector<bool> visited(size, false);
    vector<int> order;
    queue<int> queue;

    for (int start = 0; start < size; ++start) {
        if (visited[start]) {
            continue;
        }
        visited[start] = true;
        queue.push(start);
        while (!queue.empty()) {
            int vertex = queue.front();
            queue.pop();
            order.push_back(vertex);
            for (int neighbor = 0; neighbor < size; ++neighbor) {
                if (graph[vertex][neighbor] != 0 && !visited[neighbor]) {
                    visited[neighbor] = true;
                    queue.push(neighbor);
                }
            }
        }
    }
    return order;
}

// Обход списков смежности в ширину
vector<int> bfsAdjacencyList(const AdjacencyList& graph) {
    const int size = static_cast<int>(graph.size());
    vector<bool> visited(size, false);
    vector<int> order;
    queue<int> queue;

    for (int start = 0; start < size; ++start) {
        if (visited[start]) {
            continue;
        }
        visited[start] = true;
        queue.push(start);
        while (!queue.empty()) {
            int vertex = queue.front();
            queue.pop();
            order.push_back(vertex);
            for (int neighbor : graph[vertex]) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    queue.push(neighbor);
                }
            }
        }
    }
    return order;
}

// Обход матрицы очередью на связном списке
vector<int> bfsMatrixListQueue(const Matrix& graph) {
    const int size = static_cast<int>(graph.size());
    vector<bool> visited(size, false);
    vector<int> order;
    ListQueue queue;

    for (int start = 0; start < size; ++start) {
        if (visited[start]) {
            continue;
        }
        visited[start] = true;
        queue.push(start);
        while (!queue.empty()) {
            int vertex = queue.pop();
            order.push_back(vertex);
            for (int neighbor = 0; neighbor < size; ++neighbor) {
                if (graph[vertex][neighbor] != 0 && !visited[neighbor]) {
                    visited[neighbor] = true;
                    queue.push(neighbor);
                }
            }
        }
    }
    return order;
}

// Обход списков смежности очередью на связном списке
vector<int> bfsAdjacencyListListQueue(const AdjacencyList& graph) {
    const int size = static_cast<int>(graph.size());
    vector<bool> visited(size, false);
    vector<int> order;
    ListQueue queue;

    for (int start = 0; start < size; ++start) {
        if (visited[start]) {
            continue;
        }

        visited[start] = true;
        queue.push(start);

        while (!queue.empty()) {
            int vertex = queue.pop();
            order.push_back(vertex);

            for (int neighbor : graph[vertex]) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    queue.push(neighbor);
                }
            }
        }
    }

    return order;
}

// Поиск компонент связности графа с помощью BFS
vector<vector<int>> findConnectedComponents(const AdjacencyList& graph) {
    const int size = static_cast<int>(graph.size());
    vector<bool> visited(size, false);
    vector<vector<int>> components;
    queue<int> queue;

    for (int start = 0; start < size; ++start) {
        if (visited[start]) {
            continue;
        }

        // Каждая ещё не посещённая вершина начинает новую компоненту
        vector<int> component;
        visited[start] = true;
        queue.push(start);

        while (!queue.empty()) {
            int vertex = queue.front();
            queue.pop();
            component.push_back(vertex);

            for (int neighbor : graph[vertex]) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    queue.push(neighbor);
                }
            }
        }

        // Все достижимые вершины образуют одну компоненту связности
        components.push_back(component);
    }

    return components;
}

// Вывод компонент связности
void printConnectedComponents(const vector<vector<int>>& components) {
    cout << "\nКоличество компонент связности: " << components.size() << '\n';

    for (size_t i = 0; i < components.size(); ++i) {
        cout << "Компонента " << i + 1 << ": ";
        for (int vertex : components[i]) {
            cout << vertex + 1 << ' ';
        }
        if (components[i].size() == 1) {
            cout << "(изолированная вершина)";
        }
        cout << '\n';
    }
}

// Измерение среднего времени обхода матрицы
double measureTime(const Matrix& graph, bool useListQueue, int repetitions) {
    volatile size_t result = 0;
    const auto begin = chrono::steady_clock::now();
    for (int i = 0; i < repetitions; ++i) {
        if (useListQueue) {
            result += bfsMatrixListQueue(graph).size();
        } else {
            result += bfsMatrix(graph).size();
        }
    }
    const auto end = chrono::steady_clock::now();
    (void)result;
    return chrono::duration<double, milli>(end - begin).count() / repetitions;
}

// Измерение среднего времени обхода списков смежности
double measureTimeAdjacencyList(const AdjacencyList& graph,
                                bool useListQueue, int repetitions) {
    volatile size_t result = 0;
    const auto begin = chrono::steady_clock::now();
    for (int i = 0; i < repetitions; ++i) {
        if (useListQueue) {
            result += bfsAdjacencyListListQueue(graph).size();
        } else {
            result += bfsAdjacencyList(graph).size();
        }
    }
    const auto end = chrono::steady_clock::now();
    (void)result;
    return chrono::duration<double, milli>(end - begin).count() / repetitions;
}

// Сравнение времени работы четырёх вариантов BFS
void benchmark(mt19937& generator) {
    const vector<int> sizes{100, 300, 600, 1000, 2000};
    cout << "\nСравнение обходов, среднее время в миллисекундах\n";
    cout << "Вершины | Матрица (queue) | Матрица (ListQueue) | Список (queue) | Список (ListQueue)\n";

    for (int size : sizes) {
        Matrix graph = generateMatrix(size, 0.03, generator);
        AdjacencyList list = makeAdjacencyList(graph);

        int repetitions = size <= 100 ? 100 : (size <= 300 ? 30 : 10);

        double matrixStandard = measureTime(graph, false, repetitions);
        double matrixCustom = measureTime(graph, true, repetitions);
        double listStandard = measureTimeAdjacencyList(list, false, repetitions);
        double listCustom = measureTimeAdjacencyList(list, true, repetitions);

        cout << setw(7) << size
             << fixed << setprecision(4)
             << " | " << setw(15) << matrixStandard
             << " | " << setw(19) << matrixCustom
             << " | " << setw(14) << listStandard
             << " | " << setw(18) << listCustom << '\n';
    }
}

// Запуск программы
int main() {
    mt19937 generator(random_device{}());
    int size;
    double probability;
    int start;

    while (true) {
        cout << "Введите количество вершин: ";
        if (cin >> size && size > 0) {
            break;
        }
        cout << "Количество вершин должно быть положительным целым числом.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    while (true) {
        cout << "Введите вероятность ребра от 0 до 1: ";
        if (cin >> probability && probability >= 0.0 && probability <= 1.0) {
            break;
        }
        cout << "Вероятность должна быть числом в диапазоне [0, 1].\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    Matrix graph = generateMatrix(size, probability, generator);
    cout << "\nМатрица смежности:\n";
    printMatrix(graph);

    AdjacencyList list = makeAdjacencyList(graph);

    // Поиск и вывод всех компонент связности графа
    vector<vector<int>> components = findConnectedComponents(list);
    printConnectedComponents(components);

    // Проверяем, есть ли хотя бы одна неизолированная вершина
    bool hasNonIsolatedVertex = false;
    for (const auto& neighbors : list) {
        if (!neighbors.empty()) {
            hasNonIsolatedVertex = true;
            break;
        }
    }

    // Выбор начальной вершины с проверкой на изолированность
    if (hasNonIsolatedVertex) {
        while (true) {
            cout << "Введите начальную вершину от 1 до " << size << ": ";

            if (cin >> start && start >= 1 && start <= size) {
                if (list[start - 1].empty()) {
                    cout << "Вершина " << start
                         << " изолирована. Выберите другую вершину.\n";
                    continue;
                }
                break;
            }

            if (cin.eof()) {
                return 0;
            }

            cout << "Некорректный номер вершины.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    } else {
        cout << "Все вершины графа изолированы. "
             << "Выбрать неизолированную начальную вершину невозможно.\n";
    }

    vector<int> matrixOrder = bfsMatrix(graph);
    cout << "\nОбход матрицы (все компоненты): ";
    for (int vertex : matrixOrder) {
        cout << vertex + 1 << ' ';
    }
    if (hasNonIsolatedVertex) {
        cout << "\nОбход от вершины " << start << ": ";
        vector<int> fromStart;
        vector<bool> visited(size, false);
        queue<int> queue;
        int source = start - 1;
        visited[source] = true;
        queue.push(source);
        while (!queue.empty()) {
            int vertex = queue.front();
            queue.pop();
            fromStart.push_back(vertex);
            for (int neighbor = 0; neighbor < size; ++neighbor) {
                if (graph[vertex][neighbor] != 0 && !visited[neighbor]) {
                    visited[neighbor] = true;
                    queue.push(neighbor);
                }
            }
        }
        for (int vertex : fromStart) {
            cout << vertex + 1 << ' ';
        }
    }

    cout << "\nОбход списков смежности: ";
    for (int vertex : bfsAdjacencyList(list)) {
        cout << vertex + 1 << ' ';
    }

    cout << "\nОбход матрицы через ListQueue: ";
    for (int vertex : bfsMatrixListQueue(graph)) {
        cout << vertex + 1 << ' ';
    }

    cout << "\nОбход списков смежности через ListQueue: ";
    for (int vertex : bfsAdjacencyListListQueue(list)) {
        cout << vertex + 1 << ' ';
    }

    cout << '\n';

    benchmark(generator);
    return 0;
}
