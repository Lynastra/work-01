#pragma once
#include <cmath>

// Вариант 9: f(x) = 1 / sqrt((1+x)^3), интеграл от 1 до inf = sqrt(2)
inline double f(double x) { return 1.0 / ((1.0 + x) * sqrt(1.0 + x)); }

// Метод прямоугольников (h - шаг)
double rect_seq(double a, double b, double h);
double rect_omp(double a, double b, double h);

// Формула Симпсона (N - число пар отрезков, шаг = (b-a)/(2N))
double simpson_seq(double a, double b, long long N);
double simpson_omp(double a, double b, long long N);

double rect_omp_broken(double a, double b, double h);
