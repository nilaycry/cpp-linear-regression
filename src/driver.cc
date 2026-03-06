#include "regression.hpp"
#include "normalizer.hpp"
#include <random>
#include <iostream>
#include <vector>
int main(void) {
    
    std::vector<double> x,y;
    // Generating synthetic data
    std::mt19937 gen(42);
    // mean = 0.0, stddev = 0.5
    std::normal_distribution<double> noise(0.0,0.5);

    for (int i = 0; i < 100; i++) {
        // y = 2x + 1 + (we are adding noise)
        double x_i = i * 0.1;
        double y_i = 2 * x_i + 1.0 + noise(gen);
        x.push_back(x_i);
        y.push_back(y_i);        
    }
    int split = 80;
    std::vector<double> x_train(x.begin(), x.begin() + split);
    std::vector<double> y_train(y.begin(), y.begin() + split);
    std::vector<double> x_test(x.begin() + split, x.end());
    std::vector<double> y_test(y.begin() + split, y.end());

    Normalizer norm_x;
    norm_x.fit(x_train);

    std::vector<double> x_train_norm = norm_x.transform(x_train);
    std::vector<double> x_test_norm = norm_x.transform(x_test);

    LinearRegression model;
    model.train(x_train_norm, y_train, 0.01, 1000);

    double test_loss = model.computeLoss(x_test_norm, y_test);

    std::cout << "Test Loss: " << test_loss << std::endl;

    std::cout << "Weight: " << model.getWeight() << std::endl;
    std::cout << "Bias: "   << model.getBias()   << std::endl;

    // Test a few predictions
    std::cout << "\nSample predictions vs actual:" << std::endl;
    for (int i = 0; i < 5; i++) {
        double pred = model.predict(x_test_norm[i]);
        std::cout << "Predicted: " << pred << "  Actual: " << y_test[i] << std::endl;
}

}