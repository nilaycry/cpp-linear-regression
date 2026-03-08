#pragma once
#include <vector>

/**
 * @brief A utility class for normalizing data (Z-score normalization).
 * Ensures features have zero mean and unit variance.
 */
class Normalizer {
    private: 
        double mean_; // The computed mean of the fitted data
        double std_;  // The computed standard deviation of the fitted data
        
    public:
        Normalizer();
        
        /**
         * @brief Computes the mean and standard deviation from the input data.
         * @param x The dataset to base normalization parameters on.
         */
        void fit(const std::vector<double>& x);
        
        /**
         * @brief Transforms the given data using the fitted mean and standard deviation.
         * @param x The dataset to transform.
         * @return The normalized dataset.
         */
        std::vector<double> transform(const std::vector<double>& x) const;
        
        /**
         * @brief Normalizes a single data point.
         * @param x The data point to transform.
         * @return The normalized data point.
         */
        double transformSingle(double x) const;
        
        double getMean() const; // Returns the fitted mean
        double getStd() const;  // Returns the fitted standard deviation
};