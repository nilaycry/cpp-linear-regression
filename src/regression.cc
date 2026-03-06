#include "regression.hpp"
#include <stdexcept>
#include <iostream>

LinearRegression::LinearRegression(): weight(0.0), bias(0.0) {}

double LinearRegression::predict(double x) const{
    return x * weight + bias;
}

double LinearRegression::computeLoss(const std::vector<double>& x, 
                                    const std::vector<double>& y) const{                                       
    
    double loss = 0.0;

    if (x.size() != y.size()) {
        throw std::runtime_error("Invalid input dimenstions");
    }

    for (size_t i = 0; i < x.size(); i++) {
        loss += std::pow(y[i] - predict(x[i]), 2);
    }

    loss = loss / static_cast<double>(x.size());
    return loss;
}

void LinearRegression::train(const std::vector<double>& x, const std::vector<double>& y, 
                             double lr, int epochs) {
                                
    if (x.size() != y.size()) {
        throw std::runtime_error("Invalid input dimenstions");
    }
    
    for (int i = 0; i < epochs; i++) {
        // initialising the PDs to 0
        double grad_w = 0.0;
        double grad_b = 0.0;
        // calculate the values for the PD of w and b 
        for (size_t j = 0; j < x.size(); j++) {
            grad_w += x[j] * (y[j] - predict(x[j]));
            grad_b += y[j] - predict(x[j]);
        }

        grad_b = grad_b / static_cast<double>(x.size());
        grad_w = grad_w / static_cast<double>(x.size());

        // updating the weight vector
        weight += lr * grad_w;
        bias += lr * grad_b;
        //printing the Epoch and error
        std::cout << "Epoch: " << i << "    Loss: " << computeLoss(x, y) << std::endl;
    }
    
}

double LinearRegression::getWeight() const{
    return weight;
} 

double LinearRegression::getBias() const{
    return bias;
}