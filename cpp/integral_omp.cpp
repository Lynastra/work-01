#include <omp.h>
#include "integral.h"

double rect_omp(double a, double b, double h)
{
    long long n = (long long)((b - a) / h);
    long long i;
    double x, sum = 0.0;

#pragma omp parallel for private(x) reduction(+: sum)
    for (i = 0; i < n; i++)
    {
        x = a + i * h + h / 2.0;
        sum += f(x);
    }
    return sum * h;
}

double simpson_omp(double a, double b, long long N)
{
    double h = (b - a) / (2.0 * N);
    double sum4 = 0.0, sum2 = 0.0;
    long long k;

#pragma omp parallel for reduction(+: sum4)
    for (k = 1; k <= N; k++)
        sum4 += f(a + (2 * k - 1) * h);

#pragma omp parallel for reduction(+: sum2)
    for (k = 1; k <= N - 1; k++)
        sum2 += f(a + 2 * k * h);

    return h / 3.0 * (f(a) + f(b) + 4.0 * sum4 + 2.0 * sum2);
}

// Намеренно неверная версия: нет private(x) и reduction
// Чтобы не портить основной код
double rect_omp_broken(double a, double b, double h)
{
    long long n = (long long)((b - a) / h);
    long long i;
    double x, sum = 0.0;

#pragma omp parallel for
    for (i = 0; i < n; i++)
    {
        x = a + i * h + h / 2.0;   // x общая для всех потоков
        sum += f(x);               // sum общая, гонка данных
    }
    return sum * h;
}