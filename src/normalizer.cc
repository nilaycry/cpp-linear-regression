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

    // first comupute the mean    
    for (size_t i = 0; i < x.size(); i++) {
        mean_ += x[i];
    }
    mean_ = mean_ / static_cast<double>(x.size());
    // compute the standard deviation
    for (size_t i = 0; i < x.size(); i++) {
        std_ += std::pow(x[i] - mean_, 2);
    }

    std_ = std_ / static_cast<double>(x.size());
    std_ = std::sqrt(std_);

}

std::vector<double> Normalizer::transform(const std::vector<double>& x) const{

    // edge case
    if (std_ == 0.0) {
        throw std::runtime_error("Standard Deviation is 0!");
    }

    // create the output vector, and allocate the memory
    std::vector<double> norm;
    norm.resize(x.size());

    for (size_t i = 0; i < x.size(); i++) {
        norm[i] = (x[i] - mean_) / std_;
    }

    return norm;
}

double Normalizer::transformSingle(double x) const{
    return (x - mean_) / std_;
}