# Ground-Up C++ Machine Learning: Linear Regression & Matrix Algebra

A dependency-free implementation of Linear Regression built entirely from scratch in modern C++ (C++17). This project was created to develop a deep, ground-up intuition for algorithmic scaling, fundamental mathematics, and memory management in machine learning, without relying on external libraries like NumPy or scikit-learn.

## Features & Mathematical Underpinnings

This project implements the core components of a predictive model purely from mathematical first principles:

*   **Custom Matrix Engine**: A lightweight, dynamically allocated 2D matrix class supporting element-wise operations, transposition, scalar multiplication, matrix multiplication ($O(N^3)$), and full **Gauss-Jordan Elimination** for exact matrix inversion.
*   **Iterative Training (Gradient Descent)**: Computes the Mean Squared Error (MSE) loss and updates weights iteratively using analytically derived gradients.
*   **Analytical Training (Normal Equation)**: Computes the exact, closed-form global minimum in a single non-iterative step using the formula: $W = (X^T X)^{-1} X^T y$.
*   **Data Processing**: Feature scaling using Z-score Normalization to guarantee numerical stability and fast convergence during iterative training.

## Getting Started

### Prerequisites
*   A C++17 compatible compiler (e.g., `g++` or `clang`).
*   `make` build automation tool.

### Building & Running
You can compile and run the project using the included Makefile:

```bash
make clean
make
./regression
```

Executing the binary will generate synthetic data, scale it, and train two separate models (one using Gradient Descent and one using the Normal Equation). It will then output the predicted vs actual values, the learned weights, and the $R^2$ performance metrics, demonstrating that both algorithms converge to the exact same results.

## Roadmap & Future Work

As a UIUC Math & Computer Science student, this repository is part of an ongoing journey into Quantitative Finance and Low-Latency Machine Learning.

*   Previous Project: Basic Perceptron from scratch.
*   Current Project: Advanced Linear Regression and Matrix Algebra.
*   Next Steps: Ridge/Lasso Regularization and extending the core engine to support non-linear Classification (Logistic Regression).
