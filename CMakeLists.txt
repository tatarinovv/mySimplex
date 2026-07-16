cmake_minimum_required(VERSION 3.10)
project(LPBenchmark)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Укажите путь к Eigen вручную (выберите один из двух)
# Для Apple Silicon (M1/M2):
set(EIGEN_INCLUDE_PATH "/opt/homebrew/include/eigen3")
# Для Intel Mac:
# set(EIGEN_INCLUDE_PATH "/usr/local/include/eigen3")

include_directories(include ${EIGEN_INCLUDE_PATH})

set(SOURCES
    src/SimplexSolver.cpp
    src/InteriorPointSolver.cpp
    src/BenchmarkRunner.cpp
    src/TestGenerator.cpp
    main.cpp
)

add_executable(lp_benchmark ${SOURCES})

# Для macOS может потребоваться явная линковка с pthread
target_link_libraries(lp_benchmark pthread)