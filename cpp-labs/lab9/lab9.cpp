#include <iostream>
#include <cstdio>
#include <cstring>
using namespace std;

const int MAXLINE = 256;

int main()
{
    FILE *f1 = fopen("F1.txt", "w");
    if (f1 == NULL) { cout << "Ошибка создания F1." << endl; return 1; }

    char buf[MAXLINE];
    cout << "Введите 10 строк для файла F1:" << endl;
    for (int i = 0; i < 10; i++)
    {
        cout << "Строка " << i + 1 << ": ";
        cin.getline(buf, MAXLINE);
        fputs(buf, f1);
        fputs("\n", f1);
    }
    fclose(f1);

    f1 = fopen("F1.txt", "r");
    FILE *f2 = fopen("F2.txt", "w");
    if (f1 == NULL || f2 == NULL)
    {
        cout << "Ошибка открытия файлов." << endl;
        if (f1 != NULL) fclose(f1);
        if (f2 != NULL) fclose(f2);
        return 1;
    }

    int lineNumber = 0;
    while (fgets(buf, MAXLINE, f1) != NULL)
    {
        lineNumber++;
        if (lineNumber >= 4) fputs(buf, f2);
    }
    fclose(f1);
    fclose(f2);

    f2 = fopen("F2.txt", "r");
    if (f2 == NULL) { cout << "Ошибка открытия F2." << endl; return 1; }

    char lastLine[MAXLINE] = "";
    while (fgets(buf, MAXLINE, f2) != NULL)
        strcpy(lastLine, buf);
    fclose(f2);

    int length = strlen(lastLine);
    while (length > 0 && (lastLine[length - 1] == '\n' || lastLine[length - 1] == '\r'))
    {
        lastLine[length - 1] = '\0';
        length--;
    }

    int i = length - 1;
    while (i >= 0 && lastLine[i] == ' ') i--;
    int wordLength = 0;
    while (i >= 0 && lastLine[i] != ' ')
    {
        wordLength++;
        i--;
    }

    cout << "\nСодержимое F2:" << endl;
    f2 = fopen("F2.txt", "r");
    while (fgets(buf, MAXLINE, f2) != NULL) cout << buf;
    fclose(f2);

    cout << "\nКоличество символов в последнем слове F2: " << wordLength << endl;
    return 0;
}