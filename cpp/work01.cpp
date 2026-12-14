#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>
#include <cmath>
#include <omp.h>
#include "integral.h"
using namespace std;

// Результат серии запусков одного метода
struct Stat { double avg, mn, mx, value; };

// Запускает func() runs раз и собирает время (среднее, мин, макс)
template <class F>
Stat measure(F func, int runs)
{
    Stat s{ 0.0, 1e300, 0.0, 0.0 };
    for (int i = 0; i < runs; i++)
    {
        double t0 = omp_get_wtime();
        s.value = func();
        double t = omp_get_wtime() - t0;
        s.avg += t;
        if (t < s.mn) s.mn = t;
        if (t > s.mx) s.mx = t;
    }
    s.avg /= runs;
    return s;
}

int main()
{
    // параметры задачи (вариант 9)
    const double a = 1.0;
    const double b = 1e6;                                // вместо бесконечности
    const double h = 0.001;                              // шаг (1e9 итераций)
    const long long N = (long long)((b - a) / h / 2.0);  // для Симпсона
    const int runs = 5;                                  // число повторов замера

    // Первообразная F(x) = -2/sqrt(1+x), точное значение для ОБРЕЗАННОГО интеграла
    const double exact = 2.0 / sqrt(1.0 + a) - 2.0 / sqrt(1.0 + b);

    // volatile: не даёт компилятору в Release посчитать результат один раз
    volatile double av = a, bv = b, hv = h;
    volatile long long Nv = N;

    // Прогрев процессора (короткий прогон на грубом шаге)
    rect_seq(av, bv, 0.01);

    // Какие числа потоков проверять: 1, 2, 4, ... и максимум
    int maxThreads = omp_get_max_threads();
    vector<int> threads;
    for (int t = 1; t < maxThreads; t *= 2) threads.push_back(t);
    threads.push_back(maxThreads);

    ofstream csv("results.csv");
    csv << "method;threads;avg_s;min_s;max_s;value;abs_error;speedup\n";
    cout << fixed << setprecision(9);
    cout << "exact (truncated, b=1e6) = " << exact << "\n";
    cout << "sqrt(2)                  = " << sqrt(2.0) << "\n\n";

    // Печать строки результата в консоль и в файл
    auto report = [&](const char* name, int thr, const Stat& s, double baseTime)
        {
            double speedup = baseTime / s.avg;
            cout << left << setw(12) << name << " thr=" << setw(3) << thr
                << " avg=" << setprecision(4) << s.avg << "s"
                << " min=" << s.mn << " max=" << s.mx
                << " value=" << setprecision(9) << s.value
                << " err=" << scientific << setprecision(2) << fabs(s.value - exact)
                << fixed << setprecision(2) << " speedup=" << speedup << "x\n"
                << setprecision(9);
            csv << name << ";" << thr << ";" << s.avg << ";" << s.mn << ";" << s.mx
                << ";" << s.value << ";" << fabs(s.value - exact) << ";" << speedup << "\n";
        };

    // метод прямоугольников
    Stat rs = measure([&] { return rect_seq(av, bv, hv); }, runs);
    report("rect_seq", 1, rs, rs.avg);
    for (int thr : threads)
    {
        omp_set_dynamic(0);
        omp_set_num_threads(thr);
        Stat ro = measure([&] { return rect_omp(av, bv, hv); }, runs);
        report("rect_omp", thr, ro, rs.avg);
    }
    cout << "\n";

    // формула Симпсона
    Stat ss = measure([&] { return simpson_seq(av, bv, Nv); }, runs);
    report("simpson_seq", 1, ss, ss.avg);
    for (int thr : threads)
    {
        omp_set_dynamic(0);
        omp_set_num_threads(thr);
        Stat so = measure([&] { return simpson_omp(av, bv, Nv); }, runs);
        report("simpson_omp", thr, so, ss.avg);
    }

    cout << "\nResults saved to results.csv\n";

    // демонстрация гонки данных (без private и reduction)
    cout << "\nRace condition demo (no private/reduction):\n";
    omp_set_num_threads(maxThreads);
    const double hd = 0.01;
    const double bd = 1e5;
    cout << "exact:   " << (2.0 / sqrt(1.0 + a) - 2.0 / sqrt(1.0 + bd)) << "\n";
    cout << "correct: " << rect_seq(av, bd, hd) << "\n";
    for (int k = 0; k < 5; k++)
        cout << "broken run " << k << ": " << rect_omp_broken(av, bd, hd) << "\n";

    return 0;
}