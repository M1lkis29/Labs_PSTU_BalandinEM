#include <iostream>
using namespace std;

// Узел однонаправленного списка
struct SNode
{
    int data;
    SNode* next;
};

// Узел двунаправленного списка
struct DNode
{
    int data;
    DNode* next;
    DNode* prev;
};

//ОДНОНАПРАВЛЕННЫЙ СПИСОК

void printS(SNode* head)
{
    while (head != NULL)
    {
        cout << head->data << " ";
        head = head->next;
    }
    cout << endl;
}

int sizeS(SNode* head)
{
    int n = 0;
    while (head != NULL)
    {
        n++;
        head = head->next;
    }
    return n;
}

bool insertS(SNode*& head, int index, int value)
{
    if (index < 0 || index > sizeS(head)) return false;

    SNode* p = new SNode;
    p->data = value;
    if (index == 0)
    {
        p->next = head;
        head = p;
        return true;
    }

    SNode* q = head;
    for (int i = 0; i < index - 1; i++) q = q->next;
    p->next = q->next;
    q->next = p;
    return true;
}

int findS(SNode* head, int value)
{
    int i = 0;
    while (head != NULL)
    {
        if (head->data == value) return i;
        head = head->next;
        i++;
    }
    return -1;
}

bool eraseS(SNode*& head, int index)
{
    if (index < 0 || index >= sizeS(head)) return false;

    SNode* p = head;
    if (index == 0) head = head->next;
    else
    {
        for (int i = 0; i < index - 1; i++) p = p->next;
        SNode* q = p->next;
        p->next = q->next;
        p = q;
    }
    delete p;
    return true;
}

void addKS(SNode*& head, int index, int a[], int k)
{
    for (int i = 0; i < k; i++) insertS(head, index + i, a[i]);
}

void eraseKS(SNode*& head, int index, int k)
{
    for (int i = 0; i < k; i++)
        if (!eraseS(head, index)) break;
}

void sortS(SNode*& head, bool up)
{
    SNode* sorted = NULL;
    while (head != NULL)
    {
        SNode* p = head;
        head = head->next;
        if (sorted == NULL || (up ? p->data <= sorted->data : p->data >= sorted->data))
        {
            p->next = sorted;
            sorted = p;
        }
        else
        {
            SNode* q = sorted;
            while (q->next != NULL && (up ? q->next->data < p->data : q->next->data > p->data))
                q = q->next;
            p->next = q->next;
            q->next = p;
        }
    }
    head = sorted;
}

void doubleS(SNode* head)
{
    int n = sizeS(head);
    if (n == 0) return;
    SNode* p = head;
    for (int i = 0; i < n; i++)
    {
        insertS(head, sizeS(head), p->data);
        p = p->next;
    }
}

void clearS(SNode*& head)
{
    while (head != NULL)
    {
        SNode* p = head;
        head = head->next;
        delete p;
    }
}

// ================ ДВУНАПРАВЛЕННЫЙ СПИСОК ================

void printD(DNode* head)
{
    while (head != NULL)
    {
        cout << head->data << " ";
        head = head->next;
    }
    cout << endl;
}

int sizeD(DNode* head)
{
    int n = 0;
    while (head != NULL)
    {
        n++;
        head = head->next;
    }
    return n;
}

bool insertD(DNode*& head, int index, int value)
{
    if (index < 0 || index > sizeD(head)) return false;

    DNode* p = new DNode;
    p->data = value;
    if (index == 0)
    {
        p->prev = NULL;
        p->next = head;
        if (head != NULL) head->prev = p;
        head = p;
        return true;
    }

    DNode* q = head;
    for (int i = 0; i < index - 1; i++) q = q->next;
    p->prev = q;
    p->next = q->next;
    if (q->next != NULL) q->next->prev = p;
    q->next = p;
    return true;
}

int findD(DNode* head, int value)
{
    int i = 0;
    while (head != NULL)
    {
        if (head->data == value) return i;
        head = head->next;
        i++;
    }
    return -1;
}

bool eraseD(DNode*& head, int index)
{
    if (index < 0 || index >= sizeD(head)) return false;
    DNode* p = head;
    for (int i = 0; i < index; i++) p = p->next;

    if (p->prev != NULL) p->prev->next = p->next;
    else head = p->next;
    if (p->next != NULL) p->next->prev = p->prev;
    delete p;
    return true;
}

void addKD(DNode*& head, int index, int a[], int k)
{
    for (int i = 0; i < k; i++) insertD(head, index + i, a[i]);
}

void eraseKD(DNode*& head, int index, int k)
{
    for (int i = 0; i < k; i++)
        if (!eraseD(head, index)) break;
}

void sortD(DNode*& head, bool up)
{
    DNode* sorted = NULL;
    while (head != NULL)
    {
        DNode* p = head;
        head = head->next;
        p->prev = NULL;
        if (sorted == NULL || (up ? p->data <= sorted->data : p->data >= sorted->data))
        {
            p->next = sorted;
            if (sorted != NULL) sorted->prev = p;
            sorted = p;
        }
        else
        {
            DNode* q = sorted;
            while (q->next != NULL && (up ? q->next->data < p->data : q->next->data > p->data))
                q = q->next;
            p->next = q->next;
            p->prev = q;
            if (q->next != NULL) q->next->prev = p;
            q->next = p;
        }
    }
    head = sorted;
}

void doubleD(DNode* head)
{
    int n = sizeD(head);
    if (n == 0) return;
    DNode* p = head;
    for (int i = 0; i < n; i++)
    {
        int value = p->data;
        p = p->next;
        insertD(head, sizeD(head), value);
    }
}

void clearD(DNode*& head)
{
    while (head != NULL)
    {
        DNode* p = head;
        head = head->next;
        delete p;
    }
}

// ================ ПРОВЕРКА ВСЕХ ОПЕРАЦИЙ ================

void testS(SNode*& head)
{
    cout << "\nОДНОНАПРАВЛЕННЫЙ СПИСОК\nИсходный: ";
    printS(head);
    insertS(head, 0, 5);
    cout << "В начало: "; printS(head);
    insertS(head, sizeS(head), 60);
    cout << "В конец: "; printS(head);
    insertS(head, 2, 15);
    cout << "По индексу 2: "; printS(head);

    int i = findS(head, 30);
    if (i != -1) insertS(head, i, 25);
    cout << "Перед 30: "; printS(head);
    i = findS(head, 30);
    if (i != -1) insertS(head, i + 1, 35);
    cout << "После 30: "; printS(head);

    int a[] = {70, 80, 90};
    addKS(head, 2, a, 3);
    cout << "Добавили 3 элемента с индекса 2: "; printS(head);
    eraseKS(head, 2, 3);
    cout << "Удалили 3 элемента с индекса 2: "; printS(head);
    sortS(head, true);
    cout << "Сортировка по возрастанию: "; printS(head);
    sortS(head, false);
    cout << "Сортировка по убыванию: "; printS(head);
    doubleS(head);
    cout << "Удвоенный список: "; printS(head);
}

void testD(DNode*& head)
{
    cout << "\nДВУНАПРАВЛЕННЫЙ СПИСОК\nИсходный: ";
    printD(head);
    insertD(head, 0, 5);
    cout << "В начало: "; printD(head);
    insertD(head, sizeD(head), 60);
    cout << "В конец: "; printD(head);
    insertD(head, 2, 15);
    cout << "По индексу 2: "; printD(head);

    int i = findD(head, 30);
    if (i != -1) insertD(head, i, 25);
    cout << "Перед 30: "; printD(head);
    i = findD(head, 30);
    if (i != -1) insertD(head, i + 1, 35);
    cout << "После 30: "; printD(head);

    int a[] = {70, 80, 90};
    addKD(head, 2, a, 3);
    cout << "Добавили 3 элемента с индекса 2: "; printD(head);
    eraseKD(head, 2, 3);
    cout << "Удалили 3 элемента с индекса 2: "; printD(head);
    sortD(head, true);
    cout << "Сортировка по возрастанию: "; printD(head);
    sortD(head, false);
    cout << "Сортировка по убыванию: "; printD(head);
    doubleD(head);
    cout << "Удвоенный список: "; printD(head);
}

int main()
{
    SNode* sHead = NULL;
    DNode* dHead = NULL;
    int a[] = {30, 10, 50, 20, 40};

    for (int i = 0; i < 5; i++)
    {
        insertS(sHead, i, a[i]);
        insertD(dHead, i, a[i]);
    }

    testS(sHead);
    testD(dHead);

    clearS(sHead);
    clearD(dHead);
    cout << "\nПамять освобождена. Конец программы.\n";
    return 0;
}