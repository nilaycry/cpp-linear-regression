#pragma once
#include <vector>

class Normalizer {
    private: 
        double mean_;
        double std_;
    public:
        Normalizer();
        void fit(const std::vector<double>& x);
        std::vector<double> transform(const std::vector<double>& x) const;
        double transformSingle(double x) const;
        double getMean() const;
        double getStd() const;
};