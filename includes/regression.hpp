#pragma once 
#include <cmath>
#include <vector>

class LinearRegression {
    private:
        double weight;
        double bias;
    public:
        LinearRegression();
        double predict(double x) const;
        void train(const std::vector<double>& x, const std::vector<double>& y, double lr, int epochs);
        double computeLoss(const std::vector<double>& x, const std::vector<double>& y) const;
        double getWeight() const;
        double getBias() const;    

};
