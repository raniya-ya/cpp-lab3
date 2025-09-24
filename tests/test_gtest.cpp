#include "gtest/gtest.h"
#include "newton.hpp"

// --- Функции для тестирования (те же самые) ---
double func1(double x) { return x * x - 9.0; }
double func1_prime(double x) { return 2.0 * x; }

double func2(double x) { return x * x * x - x - 2.0; }
double func2_prime(double x) { return 3.0 * x * x - 1.0; }


TEST(NewtonMethodTest, SolvesQuadraticEquation) {
    // Ищем корень "3", начиная с x0 = 5
    double root1 = newton_raphson(func1, func1_prime, 5.0);
    EXPECT_NEAR(root1, 3.0, 1e-6);

    // Ищем корень "-3", начиная с x0 = -5
    double root2 = newton_raphson(func1, func1_prime, -5.0);
    EXPECT_NEAR(root2, -3.0, 1e-6);
}

TEST(NewtonMethodTest, SolvesCubicEquation) {
    double root = newton_raphson(func2, func2_prime, 2.0);
    EXPECT_NEAR(root, 1.52138, 1e-5);
}
