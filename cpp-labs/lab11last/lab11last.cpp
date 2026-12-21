
#include <iostream>
#include <fstream>
#include <cmath>
#include <iomanip>
using namespace std;

// =====================================================
// 1. ОДНОНАПРАВЛЕННЫЙ СПИСОК
// =====================================================

struct Node
{
    int data;
    Node* next;
};

Node* createNode(int value)
{
    Node* p = new Node;
    p->data = value;
    p->next = NULL;
    return p;
}

void addEnd(Node*& head, int value)
{
    Node* p = createNode(value);

    if (head == NULL)
    {
        head = p;
        return;
    }

    Node* t = head;
    while (t->next != NULL)
        t = t->next;

    t->next = p;
}

void addFirst(Node*& head, int value)
{
    Node* p = createNode(value);
    p->next = head;
    head = p;
}

void printList(Node* head)
{
    if (head == NULL)
    {
        cout << "Список пустой\n";
        return;
    }

    while (head != NULL)
    {
        cout << head->data << " ";
        head = head->next;
    }
    cout << endl;
}

void addIndex(Node*& head, int index, int value)
{
    if (index < 1)
        return;

    if (index == 1)
    {
        addFirst(head, value);
        return;
    }

    Node* t = head;

    for (int i = 1; i < index - 1 && t != NULL; i++)
        t = t->next;

    if (t == NULL)
    {
        cout << "Неверная позиция\n";
        return;
    }

    Node* p = createNode(value);
    p->next = t->next;
    t->next = p;
}

void addBefore(Node*& head, int number, int value)
{
    if (head == NULL)
        return;

    if (head->data == number)
    {
        addFirst(head, value);
        return;
    }

    Node* t = head;

    while (t->next != NULL && t->next->data != number)
        t = t->next;

    if (t->next == NULL)
    {
        cout << "Элемент не найден\n";
        return;
    }

    Node* p = createNode(value);
    p->next = t->next;
    t->next = p;
}

void addAfter(Node* head, int number, int value)
{
    while (head != NULL && head->data != number)
        head = head->next;

    if (head == NULL)
    {
        cout << "Элемент не найден\n";
        return;
    }

    Node* p = createNode(value);
    p->next = head->next;
    head->next = p;
}

void deleteIndex(Node*& head, int index)
{
    if (head == NULL || index < 1)
        return;

    if (index == 1)
    {
        Node* t = head;
        head = head->next;
        delete t;
        return;
    }

    Node* t = head;

    for (int i = 1; i < index - 1 && t != NULL; i++)
        t = t->next;

    if (t == NULL || t->next == NULL)
    {
        cout << "Неверная позиция\n";
        return;
    }

    Node* p = t->next;
    t->next = p->next;
    delete p;
}

void deleteK(Node*& head, int index, int k)
{
    for (int i = 0; i < k; i++)
        deleteIndex(head, index);
}

void addK(Node*& head, int index, int k)
{
    for (int i = 0; i < k; i++)
    {
        int value;
        cout << "Введите значение: ";
        cin >> value;
        addIndex(head, index + i, value);
    }
}

void sortList(Node*& head)
{
    Node* sorted = NULL;
    Node* current = head;
    int step = 1;

    while (current != NULL)
    {
        Node* nextNode = current->next;

        if (sorted == NULL || current->data < sorted->data)
        {
            current->next = sorted;
            sorted = current;
        }
        else
        {
            Node* t = sorted;

            while (t->next != NULL &&
                   t->next->data <= current->data)
                t = t->next;

            current->next = t->next;
            t->next = current;
        }

        head = sorted;

        cout << "Шаг " << step++ << ": ";
        printList(head);

        current = nextNode;
    }

    head = sorted;
}

void clearList(Node*& head)
{
    while (head != NULL)
        deleteIndex(head, 1);
}

// =====================================================
// 2. ДВУНАПРАВЛЕННЫЙ СПИСОК
// =====================================================

struct DNode
{
    int data;
    DNode* next;
    DNode* prev;
};

DNode* createDNode(int value)
{
    DNode* p = new DNode;
    p->data = value;
    p->next = NULL;
    p->prev = NULL;
    return p;
}

void addDEnd(DNode*& head, int value)
{
    DNode* p = createDNode(value);

    if (head == NULL)
    {
        head = p;
        return;
    }

    DNode* t = head;

    while (t->next != NULL)
        t = t->next;

    t->next = p;
    p->prev = t;
}

void addDFirst(DNode*& head, int value)
{
    DNode* p = createDNode(value);

    p->next = head;

    if (head != NULL)
        head->prev = p;

    head = p;
}

void printDList(DNode* head)
{
    if (head == NULL)
    {
        cout << "Список пустой\n";
        return;
    }

    while (head != NULL)
    {
        cout << head->data << " ";
        head = head->next;
    }
    cout << endl;
}

void printDReverse(DNode* head)
{
    if (head == NULL)
        return;

    while (head->next != NULL)
        head = head->next;

    while (head != NULL)
    {
        cout << head->data << " ";
        head = head->prev;
    }
    cout << endl;
}

void addDIndex(DNode*& head, int index, int value)
{
    if (index < 1)
        return;

    if (index == 1)
    {
        addDFirst(head, value);
        return;
    }

    DNode* t = head;

    for (int i = 1; i < index - 1 && t != NULL; i++)
        t = t->next;

    if (t == NULL)
        return;

    DNode* p = createDNode(value);

    p->next = t->next;
    p->prev = t;

    if (t->next != NULL)
        t->next->prev = p;

    t->next = p;
}

void addDBefore(DNode*& head, int number, int value)
{
    DNode* t = head;

    while (t != NULL && t->data != number)
        t = t->next;

    if (t == NULL)
    {
        cout << "Элемент не найден\n";
        return;
    }

    if (t == head)
    {
        addDFirst(head, value);
        return;
    }

    DNode* p = createDNode(value);
    p->prev = t->prev;
    p->next = t;

    t->prev->next = p;
    t->prev = p;
}

void addDAfter(DNode*& head, int number, int value)
{
    DNode* t = head;

    while (t != NULL && t->data != number)
        t = t->next;

    if (t == NULL)
    {
        cout << "Элемент не найден\n";
        return;
    }

    DNode* p = createDNode(value);

    p->next = t->next;
    p->prev = t;

    if (t->next != NULL)
        t->next->prev = p;

    t->next = p;
}

void deleteDIndex(DNode*& head, int index)
{
    if (head == NULL || index < 1)
        return;

    DNode* t = head;

    for (int i = 1; i < index && t != NULL; i++)
        t = t->next;

    if (t == NULL)
    {
        cout << "Неверная позиция\n";
        return;
    }

    if (t->prev != NULL)
        t->prev->next = t->next;
    else
        head = t->next;

    if (t->next != NULL)
        t->next->prev = t->prev;

    delete t;
}

void deleteDK(DNode*& head, int index, int k)
{
    for (int i = 0; i < k; i++)
        deleteDIndex(head, index);
}

void addDK(DNode*& head, int index, int k)
{
    for (int i = 0; i < k; i++)
    {
        int value;
        cout << "Введите значение: ";
        cin >> value;
        addDIndex(head, index + i, value);
    }
}

void sortDList(DNode*& head)
{
    DNode* sorted = NULL;
    DNode* current = head;
    int step = 1;

    while (current != NULL)
    {
        DNode* nextNode = current->next;

        if (sorted == NULL || current->data < sorted->data)
        {
            current->prev = NULL;
            current->next = sorted;

            if (sorted != NULL)
                sorted->prev = current;

            sorted = current;
        }
        else
        {
            DNode* t = sorted;

            while (t->next != NULL &&
                   t->next->data <= current->data)
                t = t->next;

            current->next = t->next;
            current->prev = t;

            if (t->next != NULL)
                t->next->prev = current;

            t->next = current;
        }

        head = sorted;

        cout << "Шаг " << step++ << ": ";
        printDList(head);

        current = nextNode;
    }

    head = sorted;
}

void clearDList(DNode*& head)
{
    while (head != NULL)
        deleteDIndex(head, 1);
}

// =====================================================
// 3. ВАРИАНТ 4: СПИСОК С ЗАПИСЬЮ И ЧТЕНИЕМ ИЗ ФАЙЛА
// =====================================================

void saveToFile(Node* head)
{
    ofstream file("list.txt");

    if (!file)
    {
        cout << "Ошибка открытия файла\n";
        return;
    }

    while (head != NULL)
    {
        file << head->data << endl;
        head = head->next;
    }

    file.close();
    cout << "Список записан в файл\n";
}

void loadFromFile(Node*& head)
{
    ifstream file("list.txt");

    if (!file)
    {
        cout << "Файл не найден\n";
        return;
    }

    clearList(head);

    int value;

    while (file >> value)
        addEnd(head, value);

    file.close();
    cout << "Список восстановлен\n";
}

void variant4()
{
    Node* head = NULL;

    int n, value, index, k;

    cout << "Сколько элементов создать? ";
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        cout << "Введите элемент: ";
        cin >> value;
        addEnd(head, value);
    }

    cout << "Исходный список: ";
    printList(head);

    cout << "Номер элемента для удаления: ";
    cin >> index;

    deleteIndex(head, index);

    cout << "После удаления: ";
    printList(head);

    cout << "Номер позиции для добавления K элементов: ";
    cin >> index;

    cout << "Количество элементов K: ";
    cin >> k;

    addK(head, index, k);

    cout << "После добавления: ";
    printList(head);

    saveToFile(head);

    clearList(head);

    cout << "После уничтожения: ";
    printList(head);

    loadFromFile(head);

    cout << "Восстановленный список: ";
    printList(head);

    clearList(head);

    cout << "Список снова уничтожен: ";
    printList(head);
}

// =====================================================
// 4. СТЕК
// =====================================================

void push(Node*& top, int value)
{
    addFirst(top, value);
}

void pop(Node*& top)
{
    deleteIndex(top, 1);
}

void printStack(Node* top)
{
    cout << "Вершина -> ";
    printList(top);
}

void stackMenu()
{
    Node* top = NULL;
    int choice, value, index, k, number;

    do
    {
        cout << "\n--- СТЕК ---\n";
        cout << "1. Добавить на вершину\n";
        cout << "2. Удалить с вершины\n";
        cout << "3. Посмотреть вершину\n";
        cout << "4. Вывести стек\n";
        cout << "5. Добавить по номеру\n";
        cout << "6. Добавить перед элементом\n";
        cout << "7. Добавить после элемента\n";
        cout << "8. Удалить по номеру\n";
        cout << "9. Удалить K элементов\n";
        cout << "10. Добавить K элементов\n";
        cout << "11. Сортировка вставками\n";
        cout << "12. Уничтожить стек\n";
        cout << "0. Назад\n";
        cout << "Ваш выбор: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Значение: ";
            cin >> value;
            push(top, value);
            break;

        case 2:
            pop(top);
            break;

        case 3:
            if (top == NULL)
                cout << "Стек пустой\n";
            else
                cout << "Верхний элемент: " << top->data << endl;
            break;

        case 4:
            printStack(top);
            break;

        case 5:
            cout << "Номер и значение: ";
            cin >> index >> value;
            addIndex(top, index, value);
            break;

        case 6:
            cout << "Перед каким элементом и какое значение: ";
            cin >> number >> value;
            addBefore(top, number, value);
            break;

        case 7:
            cout << "После какого элемента и какое значение: ";
            cin >> number >> value;
            addAfter(top, number, value);
            break;

        case 8:
            cout << "Номер: ";
            cin >> index;
            deleteIndex(top, index);
            break;

        case 9:
            cout << "Номер и количество: ";
            cin >> index >> k;
            deleteK(top, index, k);
            break;

        case 10:
            cout << "Номер и количество: ";
            cin >> index >> k;
            addK(top, index, k);
            break;

        case 11:
            sortList(top);
            break;

        case 12:
            clearList(top);
            cout << "Стек уничтожен\n";
            break;
        }

    } while (choice != 0);

    clearList(top);
}

// =====================================================
// 5. ОЧЕРЕДЬ
// =====================================================

void enqueue(Node*& front, Node*& rear, int value)
{
    Node* p = createNode(value);

    if (front == NULL)
    {
        front = p;
        rear = p;
    }
    else
    {
        rear->next = p;
        rear = p;
    }
}

void dequeue(Node*& front, Node*& rear)
{
    if (front == NULL)
    {
        cout << "Очередь пустая\n";
        return;
    }

    Node* t = front;
    front = front->next;

    if (front == NULL)
        rear = NULL;

    delete t;
}

void queueAddIndex(Node*& front, Node*& rear,
                   int index, int value)
{
    if (index == 1)
    {
        Node* p = createNode(value);
        p->next = front;
        front = p;

        if (rear == NULL)
            rear = p;

        return;
    }

    Node* t = front;

    for (int i = 1; i < index - 1 && t != NULL; i++)
        t = t->next;

    if (t == NULL)
    {
        cout << "Неверная позиция\n";
        return;
    }

    Node* p = createNode(value);
    p->next = t->next;
    t->next = p;

    if (p->next == NULL)
        rear = p;
}

void queueDeleteIndex(Node*& front, Node*& rear, int index)
{
    if (index < 1 || front == NULL)
        return;

    if (index == 1)
    {
        dequeue(front, rear);
        return;
    }

    Node* t = front;

    for (int i = 1; i < index - 1 && t != NULL; i++)
        t = t->next;

    if (t == NULL || t->next == NULL)
    {
        cout << "Неверная позиция\n";
        return;
    }

    Node* p = t->next;
    t->next = p->next;

    if (p == rear)
        rear = t;

    delete p;
}

void queueAddBefore(Node*& front, Node*& rear,
                    int number, int value)
{
    Node* t = front;
    int index = 1;

    while (t != NULL && t->data != number)
    {
        t = t->next;
        index++;
    }

    if (t == NULL)
    {
        cout << "Элемент не найден\n";
        return;
    }

    queueAddIndex(front, rear, index, value);
}

void queueAddAfter(Node*& front, Node*& rear,
                   int number, int value)
{
    Node* t = front;
    int index = 1;

    while (t != NULL && t->data != number)
    {
        t = t->next;
        index++;
    }

    if (t == NULL)
    {
        cout << "Элемент не найден\n";
        return;
    }

    queueAddIndex(front, rear, index + 1, value);
}

void queueSort(Node*& front, Node*& rear)
{
    Node* sorted = NULL;
    Node* current = front;
    int step = 1;

    while (current != NULL)
    {
        Node* nextNode = current->next;

        if (sorted == NULL || current->data < sorted->data)
        {
            current->next = sorted;
            sorted = current;
        }
        else
        {
            Node* t = sorted;

            while (t->next != NULL &&
                   t->next->data <= current->data)
                t = t->next;

            current->next = t->next;
            t->next = current;
        }

        front = sorted;

        cout << "Шаг " << step++ << ": ";
        printList(front);

        current = nextNode;
    }

    front = sorted;
    rear = front;

    while (rear != NULL && rear->next != NULL)
        rear = rear->next;
}

void clearQueue(Node*& front, Node*& rear)
{
    while (front != NULL)
        dequeue(front, rear);
}

void queueMenu()
{
    Node* front = NULL;
    Node* rear = NULL;

    int choice, value, index, k, number;

    do
    {
        cout << "\n--- ОЧЕРЕДЬ ---\n";
        cout << "1. Добавить в конец\n";
        cout << "2. Удалить первый элемент\n";
        cout << "3. Посмотреть первый элемент\n";
        cout << "4. Вывести очередь\n";
        cout << "5. Добавить по номеру\n";
        cout << "6. Добавить перед элементом\n";
        cout << "7. Добавить после элемента\n";
        cout << "8. Удалить по номеру\n";
        cout << "9. Удалить K элементов\n";
        cout << "10. Добавить K элементов\n";
        cout << "11. Сортировка вставками\n";
        cout << "12. Уничтожить очередь\n";
        cout << "0. Назад\n";
        cout << "Ваш выбор: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Значение: ";
            cin >> value;
            enqueue(front, rear, value);
            break;

        case 2:
            dequeue(front, rear);
            break;

        case 3:
            if (front == NULL)
                cout << "Очередь пустая\n";
            else
                cout << "Первый элемент: " << front->data << endl;
            break;

        case 4:
            printList(front);
            break;

        case 5:
            cout << "Номер и значение: ";
            cin >> index >> value;
            queueAddIndex(front, rear, index, value);
            break;

        case 6:
            cout << "Перед каким элементом и какое значение: ";
            cin >> number >> value;
            queueAddBefore(front, rear, number, value);
            break;

        case 7:
            cout << "После какого элемента и какое значение: ";
            cin >> number >> value;
            queueAddAfter(front, rear, number, value);
            break;

        case 8:
            cout << "Номер: ";
            cin >> index;
            queueDeleteIndex(front, rear, index);
            break;

        case 9:
            cout << "Номер и количество: ";
            cin >> index >> k;

            for (int i = 0; i < k; i++)
                queueDeleteIndex(front, rear, index);
            break;

        case 10:
            cout << "Номер и количество: ";
            cin >> index >> k;

            for (int i = 0; i < k; i++)
            {
                cout << "Введите значение: ";
                cin >> value;
                queueAddIndex(front, rear, index + i, value);
            }
            break;

        case 11:
            queueSort(front, rear);
            break;

        case 12:
            clearQueue(front, rear);
            cout << "Очередь уничтожена\n";
            break;
        }

    } while (choice != 0);

    clearQueue(front, rear);
}

// =====================================================
// 6. ЧИСЛЕННЫЕ МЕТОДЫ
// =====================================================

double f(double x)
{
    return 0.25 * x * x * x + x - 1.2502;
}

double df(double x)
{
    return 0.75 * x * x + 1;
}

double ddf(double x)
{
    return 1.5 * x;
}

double phi(double x)
{
    return 0.6 * x - 0.1 * x * x * x + 0.50008;
}

// Метод половинного деления
double bisection(double (*func)(double),
                 double a, double b, double eps)
{
    int step = 1;

    while ((b - a) / 2 > eps)
    {
        double x = (a + b) / 2;

        cout << "Шаг " << step++
             << ": a = " << a
             << ", b = " << b
             << ", x = " << x << endl;

        if (func(a) * func(x) < 0)
            b = x;
        else
            a = x;
    }

    return (a + b) / 2;
}

// Метод Ньютона
double newton(double (*func)(double),
              double (*derivative)(double),
              double (*secondDerivative)(double),
              double a, double b, double eps)
{
    double x;

    if (func(a) * secondDerivative(a) > 0)
        x = a;
    else
        x = b;

    int step = 1;

    while (true)
    {
        double nextX = x - func(x) / derivative(x);

        cout << "Шаг " << step++
             << ": x = " << nextX
             << ", разность = " << fabs(nextX - x)
             << endl;

        if (fabs(nextX - x) <= eps)
            return nextX;

        x = nextX;
    }
}

// Метод простой итерации
double iteration(double (*func)(double),
                 double x, double eps)
{
    int step = 1;

    while (true)
    {
        double nextX = func(x);

        cout << "Шаг " << step++
             << ": x = " << nextX
             << ", разность = " << fabs(nextX - x)
             << endl;

        if (fabs(nextX - x) <= eps)
            return nextX;

        x = nextX;
    }
}

void equationMenu()
{
    double a = 0;
    double b = 2;
    double eps = 0.000001;
    double result;

    int choice;

    cout << fixed << setprecision(8);

    do
    {
        cout << "\n--- ЧИСЛЕННЫЕ МЕТОДЫ ---\n";
        cout << "1. Метод половинного деления\n";
        cout << "2. Метод Ньютона\n";
        cout << "3. Метод простой итерации\n";
        cout << "0. Назад\n";
        cout << "Ваш выбор: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "\nМетод половинного деления:\n";
            result = bisection(f, a, b, eps);
            break;

        case 2:
            cout << "\nМетод Ньютона:\n";
            result = newton(f, df, ddf, a, b, eps);
            break;

        case 3:
            cout << "\nМетод простой итерации:\n";
            result = iteration(phi, 1, eps);
            break;

        default:
            continue;
        }

        if (choice >= 1 && choice <= 3)
        {
            cout << "\nНайденный корень: " << result << endl;
            cout << "Значение из условия: 1.00010000" << endl;
            cout << "Погрешность: "
                 << fabs(result - 1.0001) << endl;
        }

    } while (choice != 0);
}

// =====================================================
// 7. МЕНЮ ОДНОНАПРАВЛЕННОГО СПИСКА
// =====================================================

void listMenu()
{
    Node* head = NULL;

    int choice, value, index, k, number;

    do
    {
        cout << "\n--- ОДНОНАПРАВЛЕННЫЙ СПИСОК ---\n";
        cout << "1. Добавить в начало\n";
        cout << "2. Добавить в конец\n";
        cout << "3. Добавить по номеру\n";
        cout << "4. Добавить перед элементом\n";
        cout << "5. Добавить после элемента\n";
        cout << "6. Удалить по номеру\n";
        cout << "7. Удалить K элементов\n";
        cout << "8. Добавить K элементов\n";
        cout << "9. Вывести список\n";
        cout << "10. Сортировка вставками\n";
        cout << "11. Уничтожить список\n";
        cout << "0. Назад\n";
        cout << "Ваш выбор: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Значение: ";
            cin >> value;
            addFirst(head, value);
            break;

        case 2:
            cout << "Значение: ";
            cin >> value;
            addEnd(head, value);
            break;

        case 3:
            cout << "Номер и значение: ";
            cin >> index >> value;
            addIndex(head, index, value);
            break;

        case 4:
            cout << "Перед каким элементом и какое значение: ";
            cin >> number >> value;
            addBefore(head, number, value);
            break;

        case 5:
            cout << "После какого элемента и какое значение: ";
            cin >> number >> value;
            addAfter(head, number, value);
            break;

        case 6:
            cout << "Номер: ";
            cin >> index;
            deleteIndex(head, index);
            break;

        case 7:
            cout << "Номер и количество: ";
            cin >> index >> k;
            deleteK(head, index, k);
            break;

        case 8:
            cout << "Номер и количество: ";
            cin >> index >> k;
            addK(head, index, k);
            break;

        case 9:
            printList(head);
            break;

        case 10:
            sortList(head);
            break;

        case 11:
            clearList(head);
            cout << "Список уничтожен\n";
            break;
        }

    } while (choice != 0);

    clearList(head);
}

// =====================================================
// 8. МЕНЮ ДВУНАПРАВЛЕННОГО СПИСКА
// =====================================================

void doubleListMenu()
{
    DNode* head = NULL;

    int choice, value, index, k, number;

    do
    {
        cout << "\n--- ДВУНАПРАВЛЕННЫЙ СПИСОК ---\n";
        cout << "1. Добавить в начало\n";
        cout << "2. Добавить в конец\n";
        cout << "3. Добавить по номеру\n";
        cout << "4. Добавить перед элементом\n";
        cout << "5. Добавить после элемента\n";
        cout << "6. Удалить по номеру\n";
        cout << "7. Удалить K элементов\n";
        cout << "8. Добавить K элементов\n";
        cout << "9. Вывести список\n";
        cout << "10. Вывести в обратном порядке\n";
        cout << "11. Сортировка вставками\n";
        cout << "12. Уничтожить список\n";
        cout << "0. Назад\n";
        cout << "Ваш выбор: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Значение: ";
            cin >> value;
            addDFirst(head, value);
            break;

        case 2:
            cout << "Значение: ";
            cin >> value;
            addDEnd(head, value);
            break;

        case 3:
            cout << "Номер и значение: ";
            cin >> index >> value;
            addDIndex(head, index, value);
            break;

        case 4:
            cout << "Перед каким элементом и какое значение: ";
            cin >> number >> value;
            addDBefore(head, number, value);
            break;

        case 5:
            cout << "После какого элемента и какое значение: ";
            cin >> number >> value;
            addDAfter(head, number, value);
            break;

        case 6:
            cout << "Номер: ";
            cin >> index;
            deleteDIndex(head, index);
            break;

        case 7:
            cout << "Номер и количество: ";
            cin >> index >> k;
            deleteDK(head, index, k);
            break;

        case 8:
            cout << "Номер и количество: ";
            cin >> index >> k;
            addDK(head, index, k);
            break;

        case 9:
            printDList(head);
            break;

        case 10:
            printDReverse(head);
            break;

        case 11:
            sortDList(head);
            break;

        case 12:
            clearDList(head);
            cout << "Список уничтожен\n";
            break;
        }

    } while (choice != 0);

    clearDList(head);
}

// =====================================================
// 9. ГЛАВНАЯ ФУНКЦИЯ
// =====================================================

int main()
{
    setlocale(LC_ALL, "Russian");

    int choice;

    do
    {
        cout << "\n====================================\n";
        cout << "       ЛАБОРАТОРНАЯ РАБОТА\n";
        cout << "====================================\n";

        cout << "1. Однонаправленный список\n";
        cout << "2. Двунаправленный список\n";
        cout << "3. Задание варианта 4 (работа с файлом)\n";
        cout << "4. Стек\n";
        cout << "5. Очередь\n";
        cout << "6. Численные методы\n";
        cout << "0. Выход\n";

        cout << "\nВыберите раздел: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            listMenu();
            break;

        case 2:
            doubleListMenu();
            break;

        case 3:
            variant4();
            break;

        case 4:
            stackMenu();
            break;

        case 5:
            queueMenu();
            break;

        case 6:
            equationMenu();
            break;

        case 0:
            cout << "Программа завершена\n";
            break;

        default:
            cout << "Неверный пункт меню\n";
        }

    } while (choice != 0);

    return 0;
}