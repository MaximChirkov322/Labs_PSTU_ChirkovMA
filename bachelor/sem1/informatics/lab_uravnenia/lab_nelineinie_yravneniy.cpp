#include <iostream>
#include <cmath>
#include <iomanip>
#include <clocale>

using namespace std;

// Вариант 25: f(x) = x - 2 + sin(1/x) = 0 на [1; 2], точный корень: 1.3077
double equation(double x)    { return x - 2.0 + sin(1.0 / x); }
double derivative1(double x) { return 1.0 - cos(1.0 / x) / (x * x); }
double derivative2(double x) { return (2.0 * cos(1.0 / x)) / (x * x * x) - sin(1.0 / x) / (x * x * x * x); }
double phi(double x)         { return 2.0 - sin(1.0 / x); } // |phi'(x)| = |cos(1/x)/x^2| <= 0.54 < 1 на [1; 2]

// 1. Метод простых итераций (основной метод варианта 25)
double iteration(double (*iterFunc)(double), double a, double b, double eps)
{
    double next = b, x;
    int n = 0;
    cout << "Начальное приближение x0 = " << next << "\n";
    do {
        x = next;
        next = iterFunc(x);
        n++;
        cout << "Шаг " << setw(2) << n << ": x = " << next << "  |dx| = " << fabs(next - x) << "\n";
    } while (fabs(next - x) > eps && n < 10000);
    cout << "Итого итераций: " << n << "\n";
    return next;
}

// 2. Метод половинного деления
double bisection(double (*f)(double), double a, double b, double eps)
{
    double c = 0;
    int n = 0;
    while ((b - a) >= eps) {
        c = (a + b) / 2.0;
        n++;
        cout << "Шаг " << setw(2) << n << ": [" << a << "; " << b << "]  c = " << c << "  f(c) = " << f(c) << "\n";
        if (fabs(f(c)) < 1e-15) break;
        if (f(a) * f(c) < 0) b = c; else a = c;
    }
    cout << "Итого итераций: " << n << "\n";
    return (a + b) / 2.0;
}

// 3. Метод Ньютона (касательных)
double newton(double (*f)(double), double (*df)(double), double (*d2f)(double), double a, double b, double eps)
{
    double next = (f(a) * d2f(a) > 0) ? a : b, x;
    int n = 0;
    cout << "Начальное приближение x0 = " << next << "\n";
    do {
        x = next;
        next = x - f(x) / df(x);
        n++;
        cout << "Шаг " << setw(2) << n << ": x = " << next << "  |dx| = " << fabs(next - x) << "  f(x) = " << f(next) << "\n";
    } while (fabs(next - x) > eps && n < 10000);
    cout << "Итого итераций: " << n << "\n";
    return next;
}

int main()
{
    setlocale(LC_ALL, ".UTF8");
    double a = 1.0, b = 2.0, eps = 1e-6;

    cout << fixed << setprecision(6);
    cout << "Решение уравнения x - 2 + sin(1/x) = 0 на отрезке [" << a << "; " << b << "]\n";
    cout << "Точность eps = " << eps << " | Точное значение корня: 1.3077\n\n";

    cout << "=== 1. Метод простых итераций (основной метод варианта 25) ===\n";
    double r1 = iteration(phi, a, b, eps);
    cout << "Корень x = " << r1 << "  (f(x) = " << equation(r1) << ")\n\n";

    cout << "=== 2. Метод половинного деления ===\n";
    double r2 = bisection(equation, a, b, eps);
    cout << "Корень x = " << r2 << "  (f(x) = " << equation(r2) << ")\n\n";

    cout << "=== 3. Метод Ньютона ===\n";
    double r3 = newton(equation, derivative1, derivative2, a, b, eps);
    cout << "Корень x = " << r3 << "  (f(x) = " << equation(r3) << ")\n";

    return 0;
}
