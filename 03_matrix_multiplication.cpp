#include <iostream>
#include <vector>
#include <stdexcept>

using namespace std;

// Function to multiply two matrices
// Optimized for cache locality using i-k-j loop order
vector<vector<double>> multiplyMatrices(const vector<vector<double>>& A, 
                                        const vector<vector<double>>& B) {
    
    int rowsA = A.size();
    int colsA = A[0].size();
    int rowsB = B.size();
    int colsB = B[0].size();

    // 1. Validate dimensions
    if (colsA != rowsB) {
        throw invalid_argument("Matrix dimensions do not align for multiplication. Cols of A must equal Rows of B.");
    }

    // 2. Initialize the result matrix C with dimensions (rowsA x colsB), filled with 0.0
    vector<vector<double>> C(rowsA, vector<double>(colsB, 0.0));

    // 3. Compute the multiplication (Cache-friendly i-k-j order)
    for (int i = 0; i < rowsA; ++i) {
        for (int k = 0; k < colsA; ++k) {
            // By putting 'j' in the innermost loop, we access memory sequentially 
            // for both C[i][j] and B[k][j], avoiding expensive cache misses.
            for (int j = 0; j < colsB; ++j) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }

    return C;
}

// Helper function to print a matrix
void printMatrix(const vector<vector<double>>& matrix) {
    for (const auto& row : matrix) {
        for (double val : row) {
            cout << val << "\t";
        }
        cout << "\n";
    }
}

int main() {
    cout << "--- Quant Risk Engine: Matrix Multiplication ---\n\n";

    // Financial Example: 
    // Matrix A: Portfolio Exposures (2 Portfolios x 3 Risk Factors)
    vector<vector<double>> exposures = {
        {0.5, 0.3, 0.2}, // Portfolio 1 exposures to Factor 1, 2, 3
        {0.1, 0.8, 0.1}  // Portfolio 2 exposures to Factor 1, 2, 3
    };

    // Matrix B: Factor Returns (3 Risk Factors x 1 Return Scenario)
    vector<vector<double>> factorReturns = {
        {0.05},  // Factor 1 return: 5%
        {-0.02}, // Factor 2 return: -2%
        {0.01}   // Factor 3 return: 1%
    };

    try {
        cout << "Portfolio Exposures (A):\n";
        printMatrix(exposures);
        cout << "\nFactor Returns (B):\n";
        printMatrix(factorReturns);

        // Matrix C: Resulting Portfolio Returns (2 Portfolios x 1 Result)
        vector<vector<double>> portfolioReturns = multiplyMatrices(exposures, factorReturns);

        cout << "\nExpected Portfolio Returns (A * B):\n";
        printMatrix(portfolioReturns);

    } catch (const exception& e) {
        cerr << "Error: " << e.what() << "\n";
    }

    return 0;
}