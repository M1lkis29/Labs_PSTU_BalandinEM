#include <iostream>
#include <fstream>
using namespace std;

struct Node
{
    int key;
    Node *next;
};

Node* createList(int n)
{
    Node *first = NULL, *last = NULL;
    for (int i = 0; i < n; i++)
    {
        Node *p = new Node;
        cout << "Введите элемент " << i + 1 << ": ";
        cin >> p->key;
        p->next = NULL;
        if (first == NULL) first = p;
        else last->next = p;
        last = p;
    }
    return first;
}

void printList(Node *first)
{
    if (first == NULL) { cout << "Список пустой." << endl; return; }
    Node *p = first;
    while (p != NULL) { cout << p->key << " "; p = p->next; }
    cout << endl;
}

Node* deleteNumber(Node *first, int number)
{
    if (first == NULL || number < 1) return first;
    if (number == 1)
    {
        Node *p = first;
        first = first->next;
        delete p;
        return first;
    }
    Node *p = first;
    for (int i = 1; p != NULL && i < number - 1; i++) p = p->next;
    if (p != NULL && p->next != NULL)
    {
        Node *q = p->next;
        p->next = q->next;
        delete q;
    }
    else cout << "Элемент с таким номером не найден." << endl;
    return first;
}

Node* addK(Node *first, int position, int k)
{
    if (position < 1) position = 1;
    for (int i = 0; i < k; i++)
    {
        Node *p = new Node;
        cout << "Введите добавляемый элемент " << i + 1 << ": ";
        cin >> p->key;
        if (position == 1)
        {
            p->next = first;
            first = p;
        }
        else
        {
            Node *q = first;
            for (int j = 1; q != NULL && j < position - 1; j++) q = q->next;
            if (q == NULL)
            {
                p->next = NULL;
                if (first == NULL) first = p;
                else
                {
                    q = first;
                    while (q->next != NULL) q = q->next;
                    q->next = p;
                }
            }
            else
            {
                p->next = q->next;
                q->next = p;
            }
        }
        position++;
    }
    return first;
}

void saveList(Node *first, const char fileName[])
{
    ofstream out(fileName);
    if (!out) { cout << "Ошибка открытия файла для записи." << endl; return; }
    Node *p = first;
    while (p != NULL) { out << p->key << endl; p = p->next; }
    out.close();
}

void destroyList(Node *&first)
{
    while (first != NULL)
    {
        Node *p = first;
        first = first->next;
        delete p;
    }
}

Node* restoreList(const char fileName[])
{
    ifstream in(fileName);
    if (!in) { cout << "Ошибка открытия файла для чтения." << endl; return NULL; }
    Node *first = NULL, *last = NULL;
    int value;
    while (in >> value)
    {
        Node *p = new Node;
        p->key = value;
        p->next = NULL;
        if (first == NULL) first = p;
        else last->next = p;
        last = p;
    }
    in.close();
    return first;
}

int main()
{
    int n;
    cout << "Количество элементов списка: ";
    cin >> n;
    if (n < 0) n = 0;
    Node *first = createList(n);
    cout << "Исходный список: ";
    printList(first);

    int number;
    cout << "Номер элемента для удаления: ";
    cin >> number;
    first = deleteNumber(first, number);
    cout << "После удаления: ";
    printList(first);

    int position, k;
    cout << "Позиция для добавления K элементов: ";
    cin >> position;
    cout << "Введите K: ";
    cin >> k;
    if (k < 0) k = 0;
    first = addK(first, position, k);
    cout << "После добавления: ";
    printList(first);

    saveList(first, "list.txt");
    destroyList(first);
    cout << "После уничтожения: ";
    printList(first);

    first = restoreList("list.txt");
    cout << "Восстановленный список: ";
    printList(first);
    destroyList(first);
    return 0;
}