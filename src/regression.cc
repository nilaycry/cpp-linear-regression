#include "regression.hpp"
#include <stdexcept>
#include <iostream>

LinearRegression::LinearRegression(int numFeatures){
    // input validation
    if (numFeatures <= 0) {
        throw std::runtime_error("Invalid number of features");
    }
    
    weights_.resize(numFeatures);    
}

double LinearRegression::predict(const std::vector<double>& x) const{

    double prediction = 0.0;
    // compute the dot product with the input vector    
    for (size_t i = 0; i < x.size(); i++) {
        prediction += x[i] * weights_[i];
    }

    prediction += bias_;
    return prediction;
}

double LinearRegression::computeLoss(const std::vector<std::vector<double>>& x, 
                                    const std::vector<double>& y) const{                                       
    
    
    // input validation                                        
    if (x.size() != y.size()) {
        throw std::runtime_error("Invalid input dimenstions");
    }
    
    double loss = 0.0;
    size_t size = x.size();
    // computation for the inner sum
    for (size_t i = 0; i < size; i++) {
        loss += std::pow(y[i] - predict(x[i]), 2);  
    }
    // dividing by input length
    loss = loss / static_cast<double>(size);
    return loss;
}

void LinearRegression::train(const std::vector<std::vector<double>>& x, const std::vector<double>& y, 
                             double lr, int epochs) {
                                
    if (x.size() != y.size()) {
        throw std::runtime_error("Invalid input dimenstions");
    }
    // run the training for the number of epochs specefied 
    for (int epoch = 0; epoch < epochs; epoch++) {
        // initialising the PDs to 0
        std::vector<double> grad_w(weights_.size(), 0.0);
        double grad_b = 0.0;

        // first loop through all the training examples
        for (size_t i = 0; i < x.size(); i++) {
            // get the error for this run
            double error = y[i] - predict(x[i]);
            // update all the weights for every input feature 
            for (size_t j = 0; j < weights_.size(); j++) {
                grad_w[j] += x[i][j] * error;                
            }
            // update bias for every input feature
            grad_b += error;
        }

        // update weights vector now that the grad_w vectors has been updated
        for (size_t j = 0; j < weights_.size(); j++) {
            weights_[j] += lr * grad_w[j] / static_cast<double>(x.size());
        }
        // update the bias 
        bias_ += lr * grad_b / static_cast<double>(x.size());

        std::cout << "Epoch: " << epoch << "    Loss: " << computeLoss(x, y) << std::endl;
    }
    
}

std::vector<double> LinearRegression::getWeights() const{
    return weights_;
} 

double LinearRegression::getBias() const{
    return bias_;
}