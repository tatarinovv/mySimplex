#pragma once
#include "Problem.hpp"
#include <string>
#include <vector>

struct SolverResult {
    bool feasible = false;
    double optimalValue = 0.0;
    std::vector<double> solution;
    size_t iterations = 0;
    double timeSeconds = 0.0;
    std::string solverName;
    std::string errorMessage;
};

class ISolver {
public:
    virtual SolverResult solve(const Problem& problem) = 0;
    virtual std::string name() const = 0;   
    virtual ~ISolver() = default;
};