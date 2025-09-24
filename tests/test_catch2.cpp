// Говорим Catch2 создать здесь функцию main()
#define CATCH_CONFIG_MAIN
#include "catch2/catch_test_macros.hpp"
#include "catch2/matchers/catch_matchers_floating_point.hpp"

// Подключаем наш решатель
#include "newton.hpp"

using Catch::Matchers::WithinAbs;

// --- Функции для тестирования ---

// Пример 1: f(x) = x^2 - 9.
// Корни: 3 и -3.
// Производная (считаем на бумажке): f'(x) = 2x.
double func1(double x) { return x * x - 9.0; }
double func1_prime(double x) { return 2.0 * x; }

// Пример 2: f(x) = x^3 - x - 2.
// Реальный корень ~1.521.
// Производная (считаем на бумажке): f'(x) = 3x^2 - 1.
double func2(double x) { return x * x * x - x - 2.0; }
double func2_prime(double x) { return 3.0 * x * x - 1.0; }


TEST_CASE("Тестирование метода Ньютона с Catch2", "[newton]") {

    SECTION("Квадратное уравнение x^2 - 9 = 0") {
        // Ищем корень "3", начиная с догадки x0 = 5
        double root1 = newton_raphson(func1, func1_prime, 5.0);
        REQUIRE_THAT(root1, WithinAbs(3.0, 0.0001));

        // Ищем корень "-3", начиная с догадки x0 = -5
        double root2 = newton_raphson(func1, func1_prime, -5.0);
        REQUIRE_THAT(root2, WithinAbs(-3.0, 0.0001));
    }

    SECTION("Кубическое уравнение x^3 - x - 2 = 0") {
        double root = newton_raphson(func2, func2_prime, 2.0);
        REQUIRE_THAT(root, WithinAbs(1.52138, 0.0001));
    }
}
