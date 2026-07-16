#include "BenchmarkRunner.hpp"
#include "TestGenerator.hpp"
#include <memory>
#include "SimplexSolver.hpp"
#include "InteriorPointSolver.hpp"

int main() {
    BenchmarkRunner runner(2);
    runner.addSolver(std::make_unique<SimplexSolver>());
    runner.addSolver(std::make_unique<InteriorPointSolver>());

    runner.addTest(TestGenerator::randomLP(10, 20, 123));
    runner.addTest(TestGenerator::kleeMinty(8));
    runner.addTest(TestGenerator::kleeMinty(20));
    runner.addTest(TestGenerator::degenerate(10));
    runner.addTest(TestGenerator::illConditioned(15));
    runner.addTest(TestGenerator::knownOptimal());

    runner.runAll();
    runner.printSummary();
    return 0;
}