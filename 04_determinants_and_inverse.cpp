#include <iostream>
#include <vector>
#include <stdexcept>
#include <cmath>
#include <iomanip>

using namespace std;

// Helper to print matrix
void printMatrix(const vector<vector<double>>& matrix) {
    for (const auto& row : matrix) {
        for (double val : row) {
            cout << setw(10) << setprecision(4) << val << " ";
        }
        cout << "\n";
    }
}

// Function to find the inverse of an NxN matrix using Gauss-Jordan Elimination
vector<vector<double>> inverseMatrix(vector<vector<double>> A) {
    int n = A.size();
    
    // Validate square matrix
    for(int i = 0; i < n; i++) {
        if (A[i].size() != n) throw invalid_argument("Matrix must be square to invert.");
    }

    // Create Augmented Matrix [A | I]
    vector<vector<double>> aug(n, vector<double>(2 * n, 0.0));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            aug[i][j] = A[i][j];
        }
        aug[i][i + n] = 1.0; // Identity matrix on the right
    }

    // Gauss-Jordan Elimination with Partial Pivoting
    for (int i = 0; i < n; ++i) {
        // 1. Partial Pivoting: Find the row with the largest pivot to avoid numerical instability
        double maxEl = abs(aug[i][i]);
        int maxRow = i;
        for (int k = i + 1; k < n; ++k) {
            if (abs(aug[k][i]) > maxEl) {
                maxEl = abs(aug[k][i]);
                maxRow = k;
            }
        }

        // Swap current row with maxRow
        swap(aug[i], aug[maxRow]);

        // Check for singularity (determinant is 0)
        if (abs(aug[i][i]) < 1e-9) {
            throw runtime_error("Matrix is singular (collinear data). Cannot invert.");
        }

        // 2. Make the pivot element 1
        double pivot = aug[i][i];
        for (int j = 0; j < 2 * n; ++j) {
            aug[i][j] /= pivot;
        }

        // 3. Make all other elements in current column 0
        for (int k = 0; k < n; ++k) {
            if (k != i) {
                double factor = aug[k][i];
                for (int j = 0; j < 2 * n; ++j) {
                    aug[k][j] -= factor * aug[i][j];
                }
            }
        }
    }

    // Extract the Inverse matrix from the right side of the augmented matrix
    vector<vector<double>> inverse(n, vector<double>(n, 0.0));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            inverse[i][j] = aug[i][j + n];
        }
    }

    return inverse;
}

int main() {
    cout << "--- Quant Risk Engine: Determinants & Inverse ---\n\n";

    // Financial Context: Inverting the (X^T * X) matrix for Multiple Linear Regression
    // Let's say this matrix represents the covariance structure of 3 assets.
    vector<vector<double>> xtx_matrix = {
        {1.0, 0.5, 0.2},
        {0.5, 1.0, 0.4},
        {0.2, 0.4, 1.0}
    };

    try {
        cout << "Original Matrix (X^T * X):\n";
        printMatrix(xtx_matrix);

        vector<vector<double>> inverted_matrix = inverseMatrix(xtx_matrix);

        cout << "\nInverted Matrix (X^T * X)^-1:\n";
        printMatrix(inverted_matrix);

    } catch (const exception& e) {
        cerr << "\nModel Error: " << e.what() << "\n";
    }

    return 0;
}