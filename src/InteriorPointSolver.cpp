#include "InteriorPointSolver.hpp"

#include <Eigen/Dense>
#include <chrono>
#include <iostream>
#include <limits>

using namespace Eigen;

std::string InteriorPointSolver::name() const
{
    return "Interior Point Solver";
}

SolverResult InteriorPointSolver::solve(const Problem& problem)
{
    auto startTime = std::chrono::high_resolution_clock::now();

    SolverResult result;
    result.solverName = "InteriorPoint";

    const int m = problem.numConstraints();
    const int n = problem.numVariables();


    const int N = n + m;

    MatrixXd A(m, N);
    A.setZero();

    for (int i = 0; i < m; ++i)
    {
        for (int j = 0; j < n; ++j)
            A(i, j) = problem.A[i][j];

        A(i, n + i) = 1.0;
    }

    VectorXd b(m);

    for (int i = 0; i < m; ++i)
        b(i) = problem.b[i];

    VectorXd c(N);
    c.setZero();

    for (int j = 0; j < n; ++j)
    {
        c(j) = problem.maximize
            ? -problem.c[j]
            : problem.c[j];
    }


    VectorXd x = VectorXd::Ones(N);


    for (int i = 0; i < m; ++i)
    {
        double ax = 0.0;

        for (int j = 0; j < n; ++j)
            ax += A(i, j);

        x(n + i) = std::max(1.0, b(i) - ax + 1.0);
    }

    VectorXd y = VectorXd::Zero(m);

    VectorXd z = VectorXd::Ones(N);

    const double tol = 1e-8;
    const int maxIter = 100;

    int iter = 0;

    for (; iter < maxIter; ++iter)
    {
        VectorXd rp = A * x - b;

        VectorXd rd = A.transpose() * y + z - c;

        double mu = x.dot(z) / N;

        if (rp.norm() < tol &&
            rd.norm() < tol &&
            mu < tol)
        {
            break;
        }


        VectorXd invZ = z.cwiseInverse();

        VectorXd xOverZ = x.cwiseQuotient(z);

        MatrixXd XZ = xOverZ.asDiagonal();

        MatrixXd M = A * XZ * A.transpose();


        double sigma = 0.1;


        VectorXd rc =
            x.array() * z.array()
            - sigma * mu;

        VectorXd rhs =
            -rp
            + A * invZ.asDiagonal() * (rc - x.cwiseProduct(rd));


        LDLT<MatrixXd> ldlt(M);

        if (ldlt.info() != Success)
        {
            result.feasible = false;
            break;
        }

        VectorXd dy = ldlt.solve(rhs);


        VectorXd dz =
            -rd - A.transpose() * dy;

        VectorXd dx =
            (-rc - x.cwiseProduct(dz))
            .cwiseQuotient(z);


        double alphaPrimal = 1.0;
        double alphaDual = 1.0;

        for (int i = 0; i < N; ++i)
        {
            if (dx(i) < 0.0)
            {
                alphaPrimal = std::min(
                    alphaPrimal,
                    -0.99 * x(i) / dx(i));
            }

            if (dz(i) < 0.0)
            {
                alphaDual = std::min(
                    alphaDual,
                    -0.99 * z(i) / dz(i));
            }
        }


        x += alphaPrimal * dx;
        y += alphaDual * dy;
        z += alphaDual * dz;



        for (int i = 0; i < N; ++i)
        {
            x(i) = std::max(x(i), 1e-12);
            z(i) = std::max(z(i), 1e-12);
        }
    }



    result.solution.resize(n);

    for (int i = 0; i < n; ++i)
        result.solution[i] = x(i);

    Map<VectorXd> sol(result.solution.data(), n);

    double obj = problem.c.size()
        ? Map<const VectorXd>(problem.c.data(), n).dot(sol)
        : 0.0;

    result.optimalValue = obj;

    if (!problem.maximize)
        result.optimalValue *= -1.0;

    result.iterations = iter;

    result.feasible = true;

    auto endTime = std::chrono::high_resolution_clock::now();

    result.timeSeconds =
        std::chrono::duration<double>(
            endTime - startTime).count();

    return result;
}