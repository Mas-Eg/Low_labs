#include <iostream>
#include <cmath>
#include <vector>
#include <omp.h>
using namespace std;

double f(double x) {
    return sin(x); 
}

double f_analytic_second(double x) {
    return -sin(x);
}

int main() {
    double a, b;
    int N=100000;
    setlocale(LC_ALL, "rus");
    cout << "Введите границы отрезка [a, b]: ";
    cin >> a >> b;

    double h = (b - a) / (N - 1); 

    vector<double> x(N), fx(N);
#pragma omp parallel for schedule(static)
    for (int i = 0; i < N; ++i) {
        x[i] = a + i * h;
        fx[i] = f(x[i]);
    }

    vector<double> d2f(N, 0.0);

    double t_start = omp_get_wtime();

#pragma omp parallel for schedule(static)
    for (int i = 1; i < N - 1; ++i) {
        d2f[i] = (fx[i - 1] - 2.0 * fx[i] + fx[i + 1]) / (h * h);
    }

    double t_end = omp_get_wtime();

    cout << "x\t\tf(x)\t\tf'' разн.\tf'' аналит.\tразность\n";
    int show = min(N, 1000);
    for (int i = 0; i < show; ++i) {
        double exact = f_analytic_second(x[i]);
        double diff = (i > 0 && i < N - 1) ? (d2f[i] - exact) : 0.0;
        cout << x[i] << "\t" << fx[i] << "\t" << d2f[i] << "\t" << exact << "\t" << diff << "\n";
    }

    cout << "\nВремя параллельного вычисления производной: " << (t_end - t_start) << " сек.\n";
    cout << "Использовано потоков: " << omp_get_max_threads() << "\n";

    return 0;
}
