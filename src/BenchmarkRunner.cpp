#include "BenchmarkRunner.hpp"
#include <iostream>
#include <iomanip>
#include <future>

BenchmarkRunner::BenchmarkRunner(size_t numThreads) : pool(numThreads) {}

void BenchmarkRunner::addSolver(std::unique_ptr<ISolver> solver) {
    solvers.push_back(std::move(solver));
}

void BenchmarkRunner::addTest(const Problem& problem) {
    tests.push_back(problem);
}

void BenchmarkRunner::runAll() {
    std::vector<std::future<void>> futures;
    
    for (auto& test : tests) {
        for (auto& solver : solvers) {
            futures.push_back(pool.enqueue([this, &test, &solver]() {
                SolverResult res = solver->solve(test);
                std::lock_guard<std::mutex> lock(resultsMutex);
                results.push_back({test.name, solver->name(), res});
            }));
        }
    }
    
    for (auto& f : futures) {
        f.get();
    }
}

void BenchmarkRunner::printSummary() const {
    std::cout << "\n========== BENCHMARK RESULTS ==========\n\n";
    std::cout << std::left << std::setw(25) << "Test" 
              << std::setw(15) << "Solver"
              << std::setw(12) << "Time(s)"
              << std::setw(12) << "Iterations"
              << std::setw(15) << "Optimal value"
              << std::setw(10) << "Feasible" << "\n";
    std::cout << std::string(90, '-') << "\n";
    
    for (const auto& item : results) {
        std::cout << std::left << std::setw(25) << item.testName
                  << std::setw(15) << item.solverName
                  << std::setw(12) << std::fixed << std::setprecision(6) << item.result.timeSeconds
                  << std::setw(12) << item.result.iterations
                  << std::setw(15) << std::setprecision(4) << item.result.optimalValue
                  << std::setw(10) << (item.result.feasible ? "Yes" : "No")
                  << "\n";
    }
}