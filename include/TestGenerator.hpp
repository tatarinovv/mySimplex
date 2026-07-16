#pragma once
#include "Problem.hpp"
#include <vector>
#include <random>

class TestGenerator {
public:
    static Problem randomLP(int m, int n, unsigned seed = 42);
    static Problem HUGErandomLP(int m, int n, unsigned seed = 42);
    static Problem kleeMinty(int n);           // экспоненциальный случай для симплекса
    static Problem degenerate(int n);          // вырожденная задача
    static Problem illConditioned(int n);      // плохо обусловленная
    static Problem knownOptimal();
};