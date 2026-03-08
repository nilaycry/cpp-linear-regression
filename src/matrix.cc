#include "matrix.hpp"
#include <iostream>
#include <stdexcept>


Matrix::Matrix(int rows, int cols) {

    if (rows <= 0 || cols <= 0) {
        throw std::invalid_argument("Invalid matrix dimensions");
    }

    this->rows_ = rows;
    this->cols_ = cols;
    this->data_.resize(rows, std::vector<double>(cols, 0.0));
}

int Matrix::getRows() const{
    return this->rows_;
}

int Matrix::getCols() const{
    return this->cols_;
}

double Matrix::get(int row, int col) const{

    if (row < 0 || col < 0) {
        throw std::runtime_error("Matrix index out of bound");
    }

    return this->data_[row][col];
}

void Matrix::set(int row, int col, double value) {

    if (row < 0 || col < 0) {
       throw std::runtime_error("Matrix index out of bound");
    }

    this->data_[row][col] = value;
}

void Matrix::print() const{

    for (size_t i = 0; i < data_.size(); i++) {

        for (size_t j = 0; j < data_[0].size(); j++) {
            std::cout << data_[i][j] << " ";
        }
        std::cout << std::endl;
    }

}


Matrix Matrix::add(const Matrix& other) const{
    // Matrix addition requires both matrices to have identical dimensions
    if (getRows() != other.getRows() || getCols() != other.getCols()) {
        throw std::runtime_error("Invalid operation");
    }

    Matrix output(getRows(), getCols());

    // Iterate over all elements and sum corresponding components
    for (size_t i = 0; i < data_.size(); i++) {
        for (size_t j = 0; j < data_[0].size(); j++) {
            output.set(i, j, get(i, j) + other.get(i, j));            
        }
    }
    
    return output;
}

Matrix Matrix::scalarMultiply (double scalar) const {

    Matrix output(getRows(), getCols());

    // Multiply every element in the matrix by the scalar value
    for (size_t i = 0; i < data_.size(); i++) {
        for (size_t j = 0; j < data_[0].size(); j++) {
            output.set(i, j, scalar * get(i, j));
        }
    }
    return output;
}

Matrix Matrix::transpose() const {

    // Swaps dimensions: cols become rows, rows become cols
    Matrix output = Matrix(getCols(), getRows());

    // Copy element at (i, j) to (j, i)
    for (size_t i = 0; i < data_.size(); i++) {

        for (size_t j = 0; j < data_[0].size(); j++) {
            output.set(j, i, get(i, j));
        }
    }

    return output;
}


Matrix Matrix::multiply(const Matrix& other) const {

    // Matrix multiplication requires inner dimensions to match (Cols of A == Rows of B)
    if (getCols() != other.getRows()) {
        throw std::runtime_error("Invalid matrix operation");
    }

    Matrix result(getRows(), other.getCols());

    // Iterate through rows of the first matrix (A)
    for (int i = 0; i < getRows(); i++) { 

        // Iterate through columns of the second matrix (B)
        for (int j = 0; j < other.getCols(); j++) {

            double value = 0;

            // Compute the dot product of row i from A and column j from B
            for (int k = 0; k < getCols(); k++) {

                value += get(i, k) * other.get(k, j);         
            }

            // Store the computed dot product in the result matrix
            result.set(i, j, value);
        }
    }
    
    return result;    
}

Matrix Matrix::inverse() const {
    // TODO: We will implement the math for matrix inversion here!
    throw std::runtime_error("Inverse not yet implemented!");
}