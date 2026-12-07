#include <iostream>
using namespace std;

void printArray(int *a, int n)
{
    for (int i = 0; i < n; i++) cout << a[i] << " ";
    cout << endl;
}

int main()
{
    int n;
    cout << "Введите размер массива: ";
    cin >> n;
    if (n <= 0) { cout << "Размер должен быть положительным." << endl; return 1; }

    int *a = new int[n];
    cout << "Введите элементы массива:" << endl;
    for (int i = 0; i < n; i++) cin >> a[i];

    cout << "Исходный массив: ";
    printArray(a, n);

    int position;
    cout << "Номер элемента для удаления (от 1 до " << n << "): ";
    cin >> position;
    if (position < 1 || position > n)
    {
        cout << "Неверный номер." << endl;
        delete[] a;
        return 1;
    }

    int *b = new int[n - 1];
    for (int i = 0, j = 0; i < n; i++)
        if (i != position - 1) b[j++] = a[i];

    delete[] a;
    a = b;
    n--;
    cout << "После удаления: ";
    printArray(a, n);

    int k, insertPosition;
    cout << "Сколько элементов добавить (K): ";
    cin >> k;
    if (k < 0) { cout << "K не может быть отрицательным." << endl; delete[] a; return 1; }

    cout << "Номер позиции для вставки (от 1 до " << n + 1 << "): ";
    cin >> insertPosition;
    if (insertPosition < 1 || insertPosition > n + 1)
    {
        cout << "Неверная позиция." << endl;
        delete[] a;
        return 1;
    }

    int *c = new int[n + k];
    for (int i = 0; i < insertPosition - 1; i++) c[i] = a[i];

    cout << "Введите " << k << " новых элементов:" << endl;
    for (int i = 0; i < k; i++) cin >> c[insertPosition - 1 + i];

    for (int i = insertPosition - 1; i < n; i++) c[i + k] = a[i];

    delete[] a;
    a = c;
    n += k;

    cout << "Итоговый массив: ";
    printArray(a, n);
    delete[] a;
    return 0;
}