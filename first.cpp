#include <iostream>
#include <iomanip>
#include <cmath>
#include <vector>

using namespace std;

// Глобальные счётчики итераций
int newton_iterations = 0;      // Метод половинного деления
int fixed_iterations = 0;       // Метод Ньютона
int bisection_iterations = 0;   // Метод простых итераций

double f(double x) {
    return sin(x) - 2*x - 1;
}

double df(double x) {
    return cos(x) - 2;
}

double phi(double x) {
    return (sin(x) - 1) / 2; // x = ф(x)
}

// Сравнение скоростей сходимости
void compareSpeed(int iter1, int iter2, int iter3) {
    cout << "\nСкорость сходимости (итераций до ε=1e-4):\n";
    cout << "Ньютона: " << iter1 << " ← самый быстрый\n";
    cout << "Простых итераций: " << iter2 << "\n";
    cout << "Метод половинного деления (бисекция): " << iter3 << " ← самый медленный\n";
    
    if (iter1 > 0 && iter3 > 0 && iter1 * 2 < iter3) {
        cout << "\n Ньютон быстрее бисекции в " << iter3 / iter1 << " раз\n";
    }
}

// ------------------Методы решения уравнения------------------

void bisection(double a, double b, double eps) {
    cout << "\nМетод половинного деления\n";
    cout << "N\ta\t\tb\t\tb-a\n";
    
    int n = 0;
    double c;
    
    while ((b - a) > eps) {
        c = (a + b) / 2;
        cout << n << "\t" << fixed << setprecision(6) << a << "\t" << b << "\t" << (b - a) << endl;
        
        if (f(a) * f(c) < 0) {       // корень слева
            b = c;
        } else {                     // корень справа
            a = c;
        }
        n++;
    }
    
    double root = (a + b) / 2;
    cout << n << "\t" << a << "\t" << b << "\t" << (b - a) << endl;
    cout << "Корень: " << root << ", f(x) = " << f(root) << endl;
    bisection_iterations = n;  // Сохраняем кол-во итераций
}

void newton(double x0, double eps) {
    cout << "\nМетод Ньютона\n";
    cout << "N\tx_n\t\tx_{n+1}\t\t|x_{n+1} - x_n|\n";
    
    int n = 0;
    double x = x0;
    double x_next;
    
    do {
        x_next = x - f(x) / df(x);
        cout << n << "\t" << fixed << setprecision(6) << x << "\t" << x_next << "\t" << fabs(x_next - x) << endl;
        if (fabs(x_next - x) < eps){
            cout << "Корень: " << x << ", f(x) = " << f(x) << endl;
            newton_iterations = n + 1;  // Сохраняем кол-во итераций
            return;
        };
        x = x_next;
        n++;
    } while (n < 100);
    
    cout << "Корень: " << x << ", f(x) = " << f(x) << endl;
    newton_iterations = n;  // Сохраняем кол-во итераций
}

void fixedPoint(double x0, double eps) {
    cout << "\nМетод простых итераций\n";
    cout << "N\tx_n\t\tx_{n+1}\t\t|x_{n+1} - x_n|\n";
    
    int n = 0;
    double x = x0;
    double x_next;
    
    do {
        x_next = phi(x);
        cout << n << "\t" << fixed << setprecision(6) << x << "\t" << x_next << "\t" << fabs(x_next - x) << endl;
        if (fabs(x_next - x) < eps && fabs(f(x_next)) < eps) {
            cout << "Корень: " << x_next << ", f(x) = " << f(x_next) << endl;
            fixed_iterations = n + 1;  // Сохраняем кол-во итераций
            return;
        }
        x = x_next;
        n++;
    } while (n < 100);
    
    cout << "Корень: " << x << ", f(x) = " << f(x) << endl;
    fixed_iterations = n;  // Сохраняем кол-во итераций
}

int main() {
    double eps = 1e-4;
    
    // Отделённый корень: [-0.9, -0.8]
    double a = 0.8, b = 0.5;
    double c = (a+b)/2;

    bisection(a, b, eps);
    newton(c, eps);      // начальное приближение в середине интервала
    fixedPoint(c, eps);
    
    // Функция сравнения
    compareSpeed(newton_iterations, fixed_iterations, bisection_iterations);
    return 0;
}
