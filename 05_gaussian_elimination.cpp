#include <iostream>
#include <vector>
#include <cmath>
#include <stdexcept>
#include <iomanip>

using namespace std;

// Solves the linear system Ax = b using Gaussian Elimination with Partial Pivoting
vector<double> gaussianElimination(vector<vector<double>> A, vector<double> b) {
    int n = A.size();

    // Validate dimensions
    if (A[0].size() != n || b.size() != n) {
        throw invalid_argument("Matrix A must be NxN and vector b must be size N.");
    }

    // Phase 1: Forward Elimination
    for (int i = 0; i < n; ++i) {
        // Partial Pivoting: Find the row with the largest pivot
        double maxEl = abs(A[i][i]);
        int maxRow = i;
        for (int k = i + 1; k < n; ++k) {
            if (abs(A[k][i]) > maxEl) {
                maxEl = abs(A[k][i]);
                maxRow = k;
            }
        }

        // Swap the current row with the maxRow in both A and b
        swap(A[i], A[maxRow]);
        swap(b[i], b[maxRow]);

        // Check for singular matrix
        if (abs(A[i][i]) < 1e-9) {
            throw runtime_error("Matrix is singular or nearly singular. No unique solution exists.");
        }

        // Eliminate entries below the pivot
        for (int k = i + 1; k < n; ++k) {
            double factor = A[k][i] / A[i][i];
            for (int j = i; j < n; ++j) {
                if (i == j) {
                    A[k][j] = 0; // Force to zero to avoid floating point artifacts
                } else {
                    A[k][j] -= factor * A[i][j];
                }
            }
            b[k] -= factor * b[i];
        }
    }

    // Phase 2: Back Substitution
    vector<double> x(n, 0.0);
    for (int i = n - 1; i >= 0; --i) {
        double sum = 0.0;
        for (int j = i + 1; j < n; ++j) {
            sum += A[i][j] * x[j];
        }
        x[i] = (b[i] - sum) / A[i][i];
    }

    return x;
}

// Helper function to print a vector
void printVector(const vector<double>& vec, const string& name) {
    cout << name << " = [ ";
    for (double val : vec) {
        cout << fixed << setprecision(4) << val << " ";
    }
    cout << "]\n";
}

int main() {
    cout << "--- Quant Risk Engine: Gaussian Elimination ---\n\n";

    // Financial Context: Implied Bond Pricing
    // We have 3 portfolios consisting of varying amounts of 3 different Zero-Coupon Bonds.
    // Matrix A represents the quantity of each bond (columns) in each portfolio (rows).
    vector<vector<double>> portfolio_composition = {
        {10, 5, 2},  // Portfolio 1 has 10 of Bond X, 5 of Y, 2 of Z
        {3, 12, 4},  // Portfolio 2 has 3 of Bond X, 12 of Y, 4 of Z
        {1, 2, 15}   // Portfolio 3 has 1 of Bond X, 2 of Y, 15 of Z
    };

    // Vector b represents the total observed market price of each portfolio.
    vector<double> portfolio_prices = {1650.0, 1980.0, 1620.0};

    try {
        cout << "Solving for implied individual bond prices (Ax = b)...\n\n";
        
        // Solve for x (the vector of individual bond prices)
        vector<double> bond_prices = gaussianElimination(portfolio_composition, portfolio_prices);

        printVector(bond_prices, "Implied Bond Prices (X, Y, Z)");

    } catch (const exception& e) {
        cerr << "Model Error: " << e.what() << "\n";
    }

    return 0;
}