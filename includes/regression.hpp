#pragma once
#include <cmath>
#include <vector>

class LinearRegression {
private:
  std::vector<double> weights_;
  double bias_ = 0.0;

public:
  LinearRegression(int numFeatures);
  double predict(const std::vector<double> &x) const;
  void train(const std::vector<std::vector<double>> &x,
             const std::vector<double> &y, double lr, int epochs);
  double computeLoss(const std::vector<std::vector<double>> &x,
                     const std::vector<double> &y) const;
  std::vector<double> getWeights() const;
  double getBias() const;
  int getnumFeatures() const;
  double computeR2(const std::vector<std::vector<double>> &x,
                   const std::vector<double> &y) const;

  /**
   * @brief Trains the model analytically using the Normal Equation.
   *        This calculates the exact global minimum without gradient descent:
   *        W  = (X^T * X)^(-1) * X^T * Y
   * @param x The training feature matrix (list of samples).
   * @param y The training target values.
   */
  void trainAnalytical(const std::vector<std::vector<double>> &x,
                       const std::vector<double> &y);
};
