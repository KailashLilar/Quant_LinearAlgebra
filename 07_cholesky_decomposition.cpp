#include <iostream>
#include <vector>
#include <cmath>
#include <stdexcept>
#include <iomanip>

using namespace std;

// Helper function to print matrices beautifully
void printMatrix(const vector<vector<double>>& matrix, const string& name) {
    cout << name << ":\n";
    for (const auto& row : matrix) {
        for (double val : row) {
            cout << setw(10) << setprecision(4) << val << " ";
        }
        cout << "\n";
    }
    cout << "\n";
}

// Computes the Cholesky Decomposition (Matrix L) of a symmetric positive-definite matrix A
vector<vector<double>> choleskyDecomposition(const vector<vector<double>>& A) {
    int n = A.size();
    
    // 1. Validate the matrix is square
    if (n == 0 || A[0].size() != n) {
        throw invalid_argument("Matrix must be square.");
    }

    // Initialize the lower triangular matrix L with zeros
    vector<vector<double>> L(n, vector<double>(n, 0.0));

    // 2. Compute L using the Cholesky-Banachiewicz algorithm
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j <= i; ++j) {
            double sum = 0.0;

            // If it's a diagonal element
            if (j == i) {
                for (int k = 0; k < j; ++k) {
                    sum += pow(L[j][k], 2);
                }
                
                double val = A[j][j] - sum;
                
                // Critical Quant Safety Check: Positive Definite constraint
                if (val <= 0.0) {
                    throw runtime_error("Matrix is not positive-definite. Cholesky decomposition failed.");
                }
                
                L[j][j] = sqrt(val);
            } 
            // If it's a lower off-diagonal element
            else {
                for (int k = 0; k < j; ++k) {
                    sum += (L[i][k] * L[j][k]);
                }
                L[i][j] = (A[i][j] - sum) / L[j][j];
            }
        }
    }

    // Explicitly enforce symmetry validation check 
    // (In a prod environment, you might check A[i][j] == A[j][i] beforehand)

    return L;
}

int main() {
    cout << "--- Quant Risk Engine: Cholesky Decomposition ---\n\n";

    // Financial Context: A 3x3 Correlation Matrix of Asset Returns
    // This matrix is Symmetric and Positive-Definite.
    vector<vector<double>> correlation_matrix = {
        {1.00, 0.60, 0.30},
        {0.60, 1.00, 0.50},
        {0.30, 0.50, 1.00}
    };

    try {
        printMatrix(correlation_matrix, "Original Correlation Matrix (A)");

        // Decompose A into L
        vector<vector<double>> L = choleskyDecomposition(correlation_matrix);

        printMatrix(L, "Lower Triangular Matrix (L)");
        
        cout << "System Solved Successfully.\n";
        cout << "You can now multiply L by a vector of independent random standard normal variables\n";
        cout << "to generate correlated asset paths for a Monte Carlo options pricing model.\n";

    } catch (const exception& e) {
        cerr << "Model Error: " << e.what() << "\n";
    }

    return 0;
}