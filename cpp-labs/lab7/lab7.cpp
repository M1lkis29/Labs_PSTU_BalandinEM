#include <iostream>
#include <stdarg.h>
using namespace std;

struct Complex { double real; double imag; };

int subtract(int a, int b) { return a - b; }

Complex subtract(Complex a, Complex b)
{
    Complex c;
    c.real = a.real - b.real;
    c.imag = a.imag - b.imag;
    return c;
}

// n - количество целых параметров, далее числа идут парами
int sum(int n, ...)
{
    va_list args;
    va_start(args, n);
    int result = 0;
    for (int i = 0; i < n; i += 2)
    {
        int a = va_arg(args, int);
        int b = va_arg(args, int);
        result += a * b;
    }
    va_end(args);
    return result;
}

int main()
{
    int a, b;
    cout << "Введите два целых числа: ";
    cin >> a >> b;
    cout << "Разность: " << subtract(a, b) << endl;

    Complex x, y;
    cout << "Введите действительную и мнимую части первого комплексного числа: ";
    cin >> x.real >> x.imag;
    cout << "Введите действительную и мнимую части второго комплексного числа: ";
    cin >> y.real >> y.imag;
    Complex z = subtract(x, y);
    cout << "Разность комплексных чисел: " << z.real << " + (" << z.imag << ")i" << endl;

    cout << "8 параметров: " << sum(8, 1,2,3,4,5,6,7,8) << endl;
    cout << "10 параметров: " << sum(10, 1,2,3,4,5,6,7,8,9,10) << endl;
    cout << "12 параметров: " << sum(12, 1,2,3,4,5,6,7,8,9,10,11,12) << endl;
    return 0;
}