#include "SimplexSolver.hpp"
#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <limits>
#include <chrono>
#include <iomanip>

using namespace std;

// Константы
static const long double EPS = 1e-9;
static const long double TINY = 1e-12;
static const int MAX_ITER = 10000;
static const long double LARGE_VALUE_THRESHOLD = 1e20;

class SimpleSimplex {
private:
    vector<vector<long double>> A;
    vector<long double> b;
    vector<long double> c;
    int m, n;
    bool maximize;

public:
    SimpleSimplex(const Problem& prob) {
        m = prob.numConstraints();
        n = prob.numVariables();
        maximize = prob.maximize;

        A.resize(m, vector<long double>(n));
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < n; ++j)
                A[i][j] = (long double)prob.A[i][j];

        b.resize(m);
        for (int i = 0; i < m; ++i) b[i] = (long double)prob.b[i];

        c.resize(n);
        for (int j = 0; j < n; ++j) c[j] = (long double)prob.c[j];

        // Приводим все b[i] >= 0
        for (int i = 0; i < m; ++i) {
            if (b[i] < -EPS) {
                for (int j = 0; j < n; ++j) A[i][j] = -A[i][j];
                b[i] = -b[i];
            }
        }

        // Если минимизация — меняем знак c
        if (!maximize) {
            for (int j = 0; j < n; ++j) c[j] = -c[j];
        }
    }

    SolverResult solve() {
        SolverResult result;
        result.solverName = "Simplex";

        int totalVars = n + m;  // переменные + slack'и
        vector<vector<long double>> tableau(m + 1, vector<long double>(totalVars + 1, 0.0L));
        vector<int> basis(m);

        // Заполнение таблицы
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                tableau[i][j] = A[i][j];
            }
            tableau[i][n + i] = 1.0L;           // slack переменная
            tableau[i][totalVars] = b[i];
            basis[i] = n + i;
        }

        for (int j = 0; j < n; ++j) {
            tableau[m][j] = -c[j];
        }

    
        fullScaling(tableau, totalVars);
        size_t iterations = 0;
        bool unbounded = false;

        while (iterations < MAX_ITER) {
            int pivotCol = -1;
            long double mostNegative = -EPS;

            for (int j = 0; j < totalVars; ++j) {
                if (tableau[m][j] < mostNegative) {
                    mostNegative = tableau[m][j];
                    pivotCol = j;
                }
            }

            if (pivotCol == -1) break;
            int pivotRow = -1;
            long double minRatio = numeric_limits<long double>::max();

            for (int i = 0; i < m; ++i) {
                long double a = tableau[i][pivotCol];
                if (a > EPS) {
                    long double ratio = tableau[i][totalVars] / a;
                    if (ratio < minRatio && ratio > -EPS) {
                        minRatio = ratio;
                        pivotRow = i;
                    }
                }
            }

            if (pivotRow == -1) {
                unbounded = true;
                break;
            }
            performPivot(tableau, pivotRow, pivotCol, totalVars);
            basis[pivotRow] = pivotCol;

            if (iterations % 40 == 0) {
                cleanupSmallValues(tableau, totalVars);
            }

            iterations++;
        }

        if (unbounded) {
            result.feasible = false;
            result.errorMessage = "Unbounded problem";
            return result;
        }

        result.feasible = true;
        result.iterations = iterations;
        result.solution.assign(n, 0.0);

        for (int i = 0; i < m; ++i) {
            if (basis[i] < n) {
                result.solution[basis[i]] = (double)tableau[i][totalVars];
            }
        }

        long double optimal = tableau[m][totalVars];
        result.optimalValue = (double)(maximize ? optimal : -optimal);

        
        if (fabsl(result.optimalValue) > LARGE_VALUE_THRESHOLD) {
            result.errorMessage = "Warning: extremely large objective value (possible instability)";
        }

        return result;
    }

private:
    void fullScaling(vector<vector<long double>>& tableau, int totalVars) {
        int rows = tableau.size();

        for (int i = 0; i < rows; ++i) { 
            long double maxAbs = 0.0L;
            for (int j = 0; j <= totalVars; ++j) {
                maxAbs = max(maxAbs, fabsl(tableau[i][j]));
            }
            if (maxAbs > LARGE_VALUE_THRESHOLD && maxAbs < 1e30) {
                long double scale = 1.0L / maxAbs;
                for (int j = 0; j <= totalVars; ++j) {
                    tableau[i][j] *= scale;
                }
            }
        }
    }

    void performPivot(vector<vector<long double>>& tableau, int row, int col, int totalVars) {
        long double pivotVal = tableau[row][col];
        if (fabsl(pivotVal) < EPS) return;


        for (int j = 0; j <= totalVars; ++j) {
            tableau[row][j] /= pivotVal;
        }

        for (int i = 0; i < tableau.size(); ++i) {
            if (i == row) continue;
            long double factor = tableau[i][col];
            if (fabsl(factor) > EPS) {
                for (int j = 0; j <= totalVars; ++j) {
                    tableau[i][j] -= factor * tableau[row][j];
                }
            }
        }
    }

    void cleanupSmallValues(vector<vector<long double>>& tableau, int totalVars) {
        for (auto& row : tableau) {
            for (int j = 0; j <= totalVars; ++j) {
                if (fabsl(row[j]) < TINY) {
                    row[j] = 0.0L;
                }
            }
        }
    }
};

SolverResult SimplexSolver::solve(const Problem& problem) {
    auto start = chrono::high_resolution_clock::now();
    SimpleSimplex solver(problem);
    auto result = solver.solve();
    auto end = chrono::high_resolution_clock::now();
    result.timeSeconds = chrono::duration<double>(end - start).count();
    return result;
}