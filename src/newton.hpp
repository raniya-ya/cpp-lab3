#pragma once

#include <functional> // для std::function
#include <cmath>      // для fabs (модуль числа)
#include <stdexcept>  // для обработки ошибок (если понадобится)

/**
 * @brief Находит корень уравнения f(x)=0 методом Ньютона.
 *
 * @param f Функция, корень которой ищем (например, x^2 - 9).
 * @param f_prime Аналитическая (вычисленная вручную) производная функции f (например, 2x).
 * @param x0 Начальное приближение (догадка).
 * @param tolerance Допустимая погрешность (насколько близко к нулю мы хотим быть).
 * @param max_iterations Максимальное число шагов, чтобы не уйти в бесконечный цикл.
 * @return Найденный корень или NAN (Not-a-Number), если метод не сошелся.
 */
double newton_raphson(
    const std::function<double(double)>& f,
    const std::function<double(double)>& f_prime,
    double x0,
    double tolerance = 1e-7,
    int max_iterations = 100)
{
    for (int i = 0; i < max_iterations; ++i) {
        double fx = f(x0);
        double fdx = f_prime(x0);

        // Ключевая проверка: если производная равна нулю, касательная
        // параллельна оси X и никогда ее не пересечет. Делить на ноль нельзя.
        if (std::fabs(fdx) < 1e-12) {
            return NAN; // Возвращаем "не число" как признак провала
        }

        // Формула Ньютона: x_new = x_old - f(x_old) / f'(x_old)
        double step = fx / fdx;
        x0 = x0 - step;

        // Условие выхода: если шаг стал меньше нашей погрешности,
        // значит мы достаточно близко к корню.
        if (std::fabs(step) < tolerance) {
            return x0;
        }
    }

    // Если за 100 шагов не нашли корень, считаем, что метод не сошелся.
    return NAN;
}
