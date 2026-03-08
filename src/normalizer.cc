#include "normalizer.hpp"
#include <cmath>
#include <vector>
#include <stdexcept>


Normalizer::Normalizer(): mean_(0.0), std_(0.0) {}

double Normalizer::getMean() const{
    return mean_;
}

double Normalizer::getStd() const{
    return std_;
}

void Normalizer::fit(const std::vector<double>& x) {

    if (x.empty()) {
        throw std::runtime_error("Cannot fit without data");
    }

    // Step 1: Compute the mean of the input data
    for (size_t i = 0; i < x.size(); i++) {
        mean_ += x[i];
    }
    mean_ = mean_ / static_cast<double>(x.size());
    
    // Step 2: Compute the variance (sum of squared differences from the mean)
    for (size_t i = 0; i < x.size(); i++) {
        std_ += std::pow(x[i] - mean_, 2);
    }

    // Complete variance calculation by dividing by N
    std_ = std_ / static_cast<double>(x.size());
    
    // Step 3: Standard deviation is the square root of variance
    std_ = std::sqrt(std_);

}

std::vector<double> Normalizer::transform(const std::vector<double>& x) const{

    // Prevent division by zero if all data points are identical
    if (std_ == 0.0) {
        throw std::runtime_error("Standard Deviation is 0!");
    }

    // Initialize the output vector with the same size as input
    std::vector<double> norm;
    norm.resize(x.size());

    // Apply Z-score formula: (x - mean) / std to each element
    for (size_t i = 0; i < x.size(); i++) {
        norm[i] = (x[i] - mean_) / std_;
    }

    return norm;
}

double Normalizer::transformSingle(double x) const{
    // Apply Z-score formula to a single element
    return (x - mean_) / std_;
}