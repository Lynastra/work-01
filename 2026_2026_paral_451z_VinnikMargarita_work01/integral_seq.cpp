#include "integral.h"

double rect_seq(double a, double b, double h)
{
    long long n = (long long)((b - a) / h);
    double sum = 0.0;
    for (long long i = 0; i < n; i++)
    {
        double x = a + i * h + h / 2.0;
        sum += f(x);
    }
    return sum * h;
}

double simpson_seq(double a, double b, long long N)
{
    double h = (b - a) / (2.0 * N);
    double sum4 = 0.0, sum2 = 0.0;
    for (long long k = 1; k <= N; k++)
        sum4 += f(a + (2 * k - 1) * h);
    for (long long k = 1; k <= N - 1; k++)
        sum2 += f(a + 2 * k * h);
    return h / 3.0 * (f(a) + f(b) + 4.0 * sum4 + 2.0 * sum2);
}