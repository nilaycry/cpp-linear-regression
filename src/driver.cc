/**
 * @file driver.cc
 * @brief Main execution entry point for the Linear Regression project.
 * 
 * Demonstrates a complete pipeline: generating synthetic data, 
 * pre-processing it via normalization, training a multiple linear regression 
 * model using gradient descent, and validating its performance (Loss, R2).
 */
#include "regression.hpp" 
#include "normalizer.hpp" 
#include <random>          
#include <iostream>        
#include <vector>          

int main(void) {
       
    //  x: each element is a 2-element vector representing one sample's features
    //  y: corresponding target values
    std::vector<std::vector<double>> x;
    std::vector<double> y;

    
    // synthetic data generation
    // use a fixed seed so runs are repeatable (important for debugging/tests)
    std::mt19937 gen(42);            

    // distributions used to produce noise and features
    std::normal_distribution<double> noise(0.0, 0.5);        // mean 0, stddev 0.5
    std::uniform_real_distribution<double> feature(0.0, 10.0); // uniform [0,10)

    for (int i = 0; i < 100; i++) {
        // create random two independent feature values
        double x1 = feature(gen);
        double x2 = feature(gen);

        // construct target with underlying linear relationship and added noise
        //   true model: y = 3*x1 + 2*x2 + 1
        double yi = 3.0 * x1 + 2.0 * x2 + 1.0 + noise(gen);

        // append the sample into our containers
        x.push_back({x1, x2});
        y.push_back(yi);
    }


    // split the data into training and testing subsets
    //  first 80 samples for training, remaining 20 for evaluation
    int split = 80;

    std::vector<std::vector<double>> x_train(x.begin(), x.begin() + split);
    std::vector<double> y_train(y.begin(), y.begin() + split);
    std::vector<std::vector<double>> x_test(x.begin() + split, x.end());
    std::vector<double> y_test(y.begin() + split, y.end());

 
    /*
    prepare normalizers for each input dimension
    we will scale each feature column separately so the gradient
    descent used by LinearRegression converges more reliably.    
    */ 

    Normalizer norm_x1_train;
    Normalizer norm_x2_train;

    // extract individual columns from the 2D training set
    std::vector<double> x1_train, x2_train;
    for (size_t i = 0; i < x_train.size(); i++) {
        x1_train.push_back(x_train[i][0]);
        x2_train.push_back(x_train[i][1]);
    }

    // compute scaling parameters from training data only
    norm_x1_train.fit(x1_train);
    norm_x2_train.fit(x2_train);

    // apply normalization to the training inputs
    std::vector<std::vector<double>> x_train_norm;
    for (size_t i = 0; i < x_train.size(); i++) {
        x_train_norm.push_back({
            norm_x1_train.transformSingle(x_train[i][0]),
            norm_x2_train.transformSingle(x_train[i][1])
        });
    }

    std::cout << "First normalized training example: " 
          << x_train_norm[0][0] << ", " 
          << x_train_norm[0][1] << std::endl;

    // normalize test data using the same statistics obtained from training
    // (do not fit again; this ensures no information leaks from test set)

    std::vector<std::vector<double>> x_test_norm;
    for (size_t i = 0; i < x_test.size(); i++) {
        x_test_norm.push_back({
            norm_x1_train.transformSingle(x_test[i][0]),
            norm_x2_train.transformSingle(x_test[i][1])
        });
    }

    // instantiate and train the linear regression model
    // argument '2' tells the model there are two input features
    LinearRegression model(2);
    LinearRegression analytical_model(2);


    // train with the normalized training data, a learning rate, and
    // a fixed number of iterations for gradient descent.
    std::cout << "Initial prediction: " << model.predict(x_train_norm[0]) << std::endl;
    std::cout << "First y_train: " << y_train[0] << std::endl;
    std::cout << "Initial loss: " << model.computeLoss(x_train_norm, y_train) << std::endl;
    model.train(x_train_norm, y_train, 0.01, 1000);

    std::cout << "Initial prediction analytical: " << analytical_model.predict(x_train_norm[0]) << std::endl;
    std::cout << "First y_train analytrical: " << y_train[0] << std::endl;
    std::cout << "Initial loss analytical: " << analytical_model.computeLoss(x_train_norm, y_train) << std::endl;
    analytical_model.trainAnalytical(x_train_norm, y_train);

    // evaluate performance on unseen test set
    double test_loss = model.computeLoss(x_test_norm, y_test);
    std::cout << "Test Loss: " << test_loss << std::endl;
    double test_loss_anl = analytical_model.computeLoss(x_test_norm, y_test);
    std::cout << "Test Loss Analytical: " << test_loss_anl << std::endl;

    // inspect learned parameters
    std::vector<double> weights = model.getWeights();
    std::cout << "Weight 1: " << weights[0] << std::endl;
    std::cout << "Weight 2: " << weights[1] << std::endl;
    std::cout << "Bias: " << model.getBias() << std::endl;

    double r2 = model.computeR2(x_test_norm, y_test);
    std::cout << "R-squared: " << r2 << std::endl;
    return 0;
}
