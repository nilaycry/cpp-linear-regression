#include "regression.hpp"
#include "matrix.hpp"
#include <cstddef>
#include <iostream>
#include <stdexcept>

LinearRegression::LinearRegression(int numFeatures) {
  // input validation
  if (numFeatures <= 0) {
    throw std::runtime_error("Invalid number of features");
  }

  weights_.resize(numFeatures);
}

double LinearRegression::predict(const std::vector<double> &x) const {

  double prediction = 0.0;
  // Compute the dot product between input features and weights
  for (size_t i = 0; i < x.size(); i++) {
    prediction += x[i] * weights_[i];
  }

  // Add the bias term to complete linear equation: y = w*x + b
  prediction += bias_;
  return prediction;
}

double LinearRegression::computeLoss(const std::vector<std::vector<double>> &x,
                                     const std::vector<double> &y) const {

  // Ensure features and labels have the same size
  if (x.size() != y.size()) {
    throw std::runtime_error("Invalid input dimenstions");
  }

  double loss = 0.0;
  size_t size = x.size();
  // Accumulate the squared differences between true and predicted values
  for (size_t i = 0; i < size; i++) {
    loss += std::pow(y[i] - predict(x[i]), 2);
  }
  // Calculate Mean Squared Error (MSE) by averaging across all samples
  loss = loss / static_cast<double>(size);
  return loss;
}

void LinearRegression::train(const std::vector<std::vector<double>> &x,
                             const std::vector<double> &y, double lr,
                             int epochs) {

  if (x.size() != y.size()) {
    throw std::runtime_error("Invalid input dimenstions");
  }
  // Run the training loop for the specified number of epochs
  for (int epoch = 0; epoch < epochs; epoch++) {
    // Initialize the gradients for weights and bias to 0
    std::vector<double> grad_w(weights_.size(), 0.0);
    double grad_b = 0.0;

    // Loop through all training examples to compute the gradients
    for (size_t i = 0; i < x.size(); i++) {
      // Calculate the residual (error) for the current prediction
      double error = y[i] - predict(x[i]);

      // Accumulate the gradients for each weight based on error and input
      for (size_t j = 0; j < weights_.size(); j++) {
        grad_w[j] += x[i][j] * error;
      }
      // Accumulate the gradient for the bias
      grad_b += error;
    }

    // Apply gradient descent step for weights (average gradient across
    // examples)
    for (size_t j = 0; j < weights_.size(); j++) {
      weights_[j] += lr * grad_w[j] / static_cast<double>(x.size());
    }
    // Apply gradient descent step for bias
    bias_ += lr * grad_b / static_cast<double>(x.size());

    // std::cout << "Epoch: " << epoch << "    Loss: " << computeLoss(x, y) <<
    // std::endl;
  }
}

double LinearRegression::computeR2(const std::vector<std::vector<double>> &x,
                                   const std::vector<double> &y) const {

  // Ensure features and labels have the same size
  if (x.size() != y.size()) {
    throw std::runtime_error("Invalid input dimenstions");
  }
  double r_square = 1.0;

  double ss_total = 0.0; // Total sum of squares
  double ss_res = 0.0;   // Residual sum of squares
  double mean = 0.0;

  // Step 1: Compute the mean of the actual target values
  for (size_t i = 0; i < x.size(); i++) {
    mean += y[i];
  }
  mean = mean / static_cast<double>(y.size());

  // Step 2: Compute residual and total sum of squares
  for (size_t i = 0; i < x.size(); i++) {
    // Squared difference between actual and predicted (unexplained variance)
    ss_res += std::pow(y[i] - predict(x[i]), 2);
    // Squared difference between actual and mean (total variance)
    ss_total += std::pow(y[i] - mean, 2);
  }

  // Step 3: Compute R-squared score
  r_square -= ss_res / ss_total;
  return r_square;
}

void LinearRegression::trainAnalytical(
    const std::vector<std::vector<double>> &x, const std::vector<double> &y) {

  // Step 1: Construct the X matrix (N x Features+1) with a bias column of 1.0s
  Matrix X(x.size(), getnumFeatures() + 1);

  for (int i = 0; i < X.getRows(); i++) {
    X.set(i, 0, 1.0);
    for (int j = 1; j < X.getCols(); j++) {
      X.set(i, j, x[i][j - 1]);
    }
  }

  // Step 2: Construct the target Y matrix (N x 1)
  Matrix Y(y.size(), 1);

  for (size_t i = 0; i < y.size(); i++) {
    Y.set(i, 0, y[i]);
  }

  // Step 3: Compute the Normal Equation W = (X^T * X)^(-1) * X^T * Y
  Matrix X_T = X.transpose();
  Matrix X_T_x_X = X_T.multiply(X);
  Matrix inv = X_T_x_X.inverse();
  Matrix f = inv.multiply(X_T);
  Matrix final = f.multiply(Y);

  // Step 4: Extract the computed weights and bias from the resulting column
  // vector
  for (int i = 1; i < final.getRows(); i++) {
    weights_[i - 1] = final.get(i, 0);
  }

  bias_ = final.get(0, 0);
}

std::vector<double> LinearRegression::getWeights() const { return weights_; }

double LinearRegression::getBias() const { return bias_; }

int LinearRegression::getnumFeatures() const { return weights_.size(); }