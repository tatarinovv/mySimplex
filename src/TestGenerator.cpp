#include "TestGenerator.hpp"
#include "Problem.hpp"
#include <random>
#include <algorithm>
#include <cmath>

Problem TestGenerator::randomLP(int m, int n, unsigned seed) {
    std::mt19937 rng(seed);
    std::uniform_real_distribution<double> dist(-10.0, 10.0);
    std::uniform_real_distribution<double> posDist(0.0, 20.0);
    
    Problem p;
    p.name = "random_" + std::to_string(m) + "x" + std::to_string(n);
    p.maximize = true;
    p.A.resize(m, std::vector<double>(n));
    p.b.resize(m);
    p.c.resize(n);
    
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            p.A[i][j] = dist(rng);
        }
        p.b[i] = posDist(rng);  // b[i] > 0
    }
    for (int j = 0; j < n; ++j) {
        p.c[j] = dist(rng);
    }
    

    // x_j <= 100 для всех j
    for (int j = 0; j < n; ++j) {
        std::vector<double> newRow(n, 0.0);
        newRow[j] = 1.0;
        p.A.push_back(newRow);
        p.b.push_back(100.0);
    }
    // x_j >= 0 через -x_j <= 0
    for (int j = 0; j < n; ++j) {
        std::vector<double> newRow(n, 0.0);
        newRow[j] = -1.0;
        p.A.push_back(newRow);
        p.b.push_back(0.0);
    }
    
    return p;
}

Problem TestGenerator::HUGErandomLP(int m, int n, unsigned seed) {
    std::mt19937 rng(seed);
    std::uniform_real_distribution<double> dist(-100.0, 100.0);
    std::uniform_real_distribution<double> posDist(0.0, 200.0);
    
    Problem p;
    p.name = "random_" + std::to_string(m) + "x" + std::to_string(n);
    p.maximize = true;
    p.A.resize(m, std::vector<double>(n));
    p.b.resize(m);
    p.c.resize(n);
    
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            p.A[i][j] = dist(rng);
        }
        p.b[i] = posDist(rng);  // b[i] > 0
    }
    for (int j = 0; j < n; ++j) {
        p.c[j] = dist(rng);
    }
    
    for (int j = 0; j < n; ++j) {
        std::vector<double> newRow(n, 0.0);
        newRow[j] = 1.0;
        p.A.push_back(newRow);
        p.b.push_back(100.0);
    }
    // x_j >= 0 через -x_j <= 0
    for (int j = 0; j < n; ++j) {
        std::vector<double> newRow(n, 0.0);
        newRow[j] = -1.0;
        p.A.push_back(newRow);
        p.b.push_back(0.0);
    }
    
    return p;
}

Problem TestGenerator::kleeMinty(int n) {
    // Максимизировать sum_{j=1..n} 2^{n-j} x_j
    // При ограничениях: 2 * sum_{j=1}^{i-1} 2^{i-j} x_j + x_i <= 100^{i-1}, i=1..n
    // x_j >= 0
    Problem p;
    p.name = "KleeMinty_n" + std::to_string(n);
    p.maximize = true;
    p.A.resize(n, std::vector<double>(n, 0.0));
    p.b.resize(n);
    p.c.resize(n);
    
    for (int i = 0; i < n; ++i) {
        double sumCoef = 0.0;
        for (int j = 0; j < i; ++j) {
            double coef = std::pow(2.0, i - j);
            p.A[i][j] = 2.0 * coef;
            sumCoef += coef;
        }
        p.A[i][i] = 1.0;
        p.b[i] = std::pow(100.0, i);
        p.c[i] = std::pow(2.0, n - 1 - i);
    }
    return p;
}

Problem TestGenerator::degenerate(int n) {
    // вырожденная задача: много ограничений проходят через одну точку
    Problem p;
    p.name = "degenerate_" + std::to_string(n);
    p.maximize = true;
    int m = n + 2;
    p.A.resize(m, std::vector<double>(n, 1.0));
    p.b.assign(m, 1.0);
    p.c.assign(n, 1.0);
    for (int i = 0; i < m; ++i) {
        if (i < n) p.A[i][i] = 2.0;
    }
    return p;
}

Problem TestGenerator::illConditioned(int n) {
    Problem p;
    p.name = "illCond_" + std::to_string(n);
    p.maximize = true;
    p.A.resize(n, std::vector<double>(n, 0.0));
    p.b.assign(n, 1.0);
    p.c.assign(n, 1.0);

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            p.A[i][j] = std::pow(0.5, i + j);
        }
    }
    return p;
}

Problem TestGenerator::knownOptimal() {
    Problem p;
    p.name = "known_optimal_4var";
    p.maximize = true;
    
    p.A = {
        {2.0, 1.0, 0.0, 0.0},
        {1.0, 3.0, 0.0, 0.0},
        {0.0, 0.0, 1.0, 1.0},
        {0.0, 0.0, 2.0, 3.0}
    };
    p.b = {8.0, 9.0, 6.0, 12.0};
    p.c = {3.0, 5.0, 4.0, 2.0};

    // правильный ответ 43
    return p;
}