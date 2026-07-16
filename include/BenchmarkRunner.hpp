#pragma once
#include "ISolver.hpp"
#include "ThreadPool.hpp"
#include "Problem.hpp"
#include <vector>
#include <memory>
#include <functional>

struct BenchmarkItem {
    std::string testName;
    std::string solverName;
    SolverResult result;
};

class BenchmarkRunner {
public:
    BenchmarkRunner(size_t numThreads);
    void addSolver(std::unique_ptr<ISolver> solver);
    void addTest(const Problem& problem);
    void runAll();
    void printSummary() const;
    
private:
    ThreadPool pool;
    std::vector<std::unique_ptr<ISolver>> solvers;
    std::vector<Problem> tests;
    std::vector<BenchmarkItem> results;
    std::mutex resultsMutex;
};