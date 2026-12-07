#include <iostream>
#include <cstdio>
using namespace std;

struct Person
{
    char surname[30], name[30], patronymic[30];
    char address[80], phone[20];
    int age;
};

void printFile(const char fileName[])
{
    FILE *f = fopen(fileName, "rb");
    if (f == NULL) { cout << "Ошибка открытия файла." << endl; return; }
    Person p;
    int i = 1;
    cout << "\nСодержимое файла:" << endl;
    while (fread(&p, sizeof(Person), 1, f) == 1)
    {
        cout << i++ << ". " << p.surname << " " << p.name << " " << p.patronymic
             << ", адрес: " << p.address << ", телефон: " << p.phone
             << ", возраст: " << p.age << endl;
    }
    fclose(f);
}
void createFile(const char fileName[])
{
    FILE *f = fopen(fileName, "wb");
    if (f == NULL) { cout << "Ошибка создания файла." << endl; return; }
    int n;
    cout << "Количество записей (не менее 5): ";
    cin >> n;
    if (n < 5) n = 5;
    Person p;
    for (int i = 0; i < n; i++)
    {
        cout << "\nЗапись " << i + 1 << endl;
        cout << "Фамилия: "; cin >> p.surname;
        cout << "Имя: "; cin >> p.name;
        cout << "Отчество: "; cin >> p.patronymic;
        cout << "Адрес (без пробелов): "; cin >> p.address;
        cout << "Телефон: "; cin >> p.phone;
        cout << "Возраст: "; cin >> p.age;
        if (fwrite(&p, sizeof(Person), 1, f) != 1)
            cout << "Ошибка записи." << endl;
    }
    fclose(f);
}

void deleteAge(const char fileName[], int age)
{
    FILE *in = fopen(fileName, "rb");
    if (in == NULL) { cout << "Ошибка открытия файла." << endl; return; }
    FILE *out = fopen("temp.dat", "wb");
    if (out == NULL) { cout << "Ошибка создания временного файла." << endl; fclose(in); return; }
    Person p;
    while (fread(&p, sizeof(Person), 1, in) == 1)
        if (p.age != age && fwrite(&p, sizeof(Person), 1, out) != 1)
            cout << "Ошибка записи." << endl;
    fclose(in); fclose(out);
    remove(fileName); rename("temp.dat", fileName);
}

void addAfterNumber(const char fileName[], int number, Person newPerson)
{
    FILE *in = fopen(fileName, "rb");
    if (in == NULL) { cout << "Ошибка открытия файла." << endl; return; }
    FILE *out = fopen("temp.dat", "wb");
    if (out == NULL) { cout << "Ошибка создания временного файла." << endl; fclose(in); return; }
    Person p;
    int i = 0;
    bool added = false;
    if (number <= 0) { fwrite(&newPerson, sizeof(Person), 1, out); added = true; }
    while (fread(&p, sizeof(Person), 1, in) == 1)
    {
        fwrite(&p, sizeof(Person), 1, out);
        i++;
        if (i == number) { fwrite(&newPerson, sizeof(Person), 1, out); added = true; }
    }
    fclose(in); fclose(out);
    remove(fileName); rename("temp.dat", fileName);
    if (!added) cout << "Номер не найден, запись не добавлена." << endl;
}

int main()
{
    const char fileName[] = "people.dat";
    createFile(fileName);
    printFile(fileName);
    int age;
    cout << "\nВозраст для удаления: ";
    cin >> age;
    deleteAge(fileName, age);
    cout << "После удаления:" << endl;
    printFile(fileName);

    int number;
    Person p;
    cout << "\nПосле какого номера добавить запись? ";
    cin >> number;
    cout << "Фамилия: "; cin >> p.surname;
    cout << "Имя: "; cin >> p.name;
    cout << "Отчество: "; cin >> p.patronymic;
    cout << "Адрес (без пробелов): "; cin >> p.address;
    cout << "Телефон: "; cin >> p.phone;
    cout << "Возраст: "; cin >> p.age;
    addAfterNumber(fileName, number, p);
    cout << "Итоговый файл:" << endl;
    printFile(fileName);
    return 0;
}