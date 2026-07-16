#pragma once
#include "ISolver.hpp"

class InteriorPointSolver : public ISolver {
public:
    SolverResult solve(const Problem& problem) override;
    std::string name() const override;
};