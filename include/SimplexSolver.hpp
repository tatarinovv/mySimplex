#pragma once
#include "ISolver.hpp"

class SimplexSolver : public ISolver {
public:
    SolverResult solve(const Problem& problem) override;
    std::string name() const override { return "Simplex"; }
};