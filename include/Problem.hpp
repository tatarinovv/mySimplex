#pragma once
#include <vector>
#include <string>

struct Problem {
    std::string name;
    std::vector<std::vector<double>> A;
    std::vector<double> b;
    std::vector<double> c;
    bool maximize = true;

    int numConstraints() const { return (int)A.size(); }
    int numVariables() const { return (int)c.size(); }
};