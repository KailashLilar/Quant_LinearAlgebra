#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>
#include <stdexcept>

using namespace std;

// Helper to print a matrix
void printMatrix(const vector<vector<double>>& matrix, const string& name) {
    cout << name << ":\n";
    for (const auto& row : matrix) {
        for (double val : row) {
            // Clean up very small floating point numbers close to zero
            if (abs(val) < 1e-9) val = 0.0;
            cout << setw(9) << setprecision(4) << val << " ";
        }
        cout << "\n";
    }
    cout << "\n";
}

// Computes the transpose of a 2x2 matrix
vector<vector<double>> transpose(const vector<vector<double>>& A) {
    return {{A[0][0], A[1][0]}, {A[0][1], A[1][1]}};
}

// Multiplies two 2x2 matrices
vector<vector<double>> multiply(const vector<vector<double>>& A, const vector<vector<double>>& B) {
    vector<vector<double>> C(2, vector<double>(2, 0.0));
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
            for (int k = 0; k < 2; ++k) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
    return C;
}

// 2x2 SVD Implementation using the A^T * A analytical method
void computeSVD2x2(const vector<vector<double>>& A) {
    // 1. Calculate A^T * A
    vector<vector<double>> AT = transpose(A);
    vector<vector<double>> ATA = multiply(AT, A);

    // 2. Find eigenvalues of ATA (which are the squares of singular values)
    // Using characteristic equation: lambda^2 - trace*lambda + det = 0
    double trace = ATA[0][0] + ATA[1][1];
    double det = (ATA[0][0] * ATA[1][1]) - (ATA[0][1] * ATA[1][0]);
    
    // Quadratic formula
    double discriminant = sqrt(trace * trace - 4 * det);
    double lambda1 = (trace + discriminant) / 2.0;
    double lambda2 = (trace - discriminant) / 2.0;

    // Singular values (Sigma) are the square roots of the eigenvalues
    double sigma1 = sqrt(max(0.0, lambda1));
    double sigma2 = sqrt(max(0.0, lambda2));

    vector<vector<double>> Sigma = {
        {sigma1, 0.0},
        {0.0, sigma2}
    };

    // 3. Find eigenvectors of ATA (which forms V)
    vector<vector<double>> V(2, vector<double>(2, 0.0));
    
    // Eigenvector for lambda1
    if (abs(ATA[0][1]) > 1e-9) {
        V[0][0] = lambda1 - ATA[1][1];
        V[1][0] = ATA[1][0];
    } else {
        V[0][0] = 1.0; V[1][0] = 0.0;
    }
    // Normalize V1
    double norm1 = sqrt(V[0][0]*V[0][0] + V[1][0]*V[1][0]);
    V[0][0] /= norm1; V[1][0] /= norm1;

    // Eigenvector for lambda2 (must be orthogonal to V1 in 2D)
    V[0][1] = -V[1][0];
    V[1][1] = V[0][0];

    vector<vector<double>> VT = transpose(V);

    // 4. Find U using U = A * V * Sigma^-1
    vector<vector<double>> U(2, vector<double>(2, 0.0));
    if (sigma1 > 1e-9) {
        U[0][0] = (A[0][0]*V[0][0] + A[0][1]*V[1][0]) / sigma1;
        U[1][0] = (A[1][0]*V[0][0] + A[1][1]*V[1][0]) / sigma1;
    }
    if (sigma2 > 1e-9) {
        U[0][1] = (A[0][0]*V[0][1] + A[0][1]*V[1][1]) / sigma2;
        U[1][1] = (A[1][0]*V[0][1] + A[1][1]*V[1][1]) / sigma2;
    }

    // 5. Display the Factorization
    printMatrix(U, "Matrix U (Left Singular Vectors)");
    printMatrix(Sigma, "Matrix Sigma (Singular Values)");
    printMatrix(VT, "Matrix V^T (Right Singular Vectors Transposed)");

    // 6. Verification: Reconstruct A
    vector<vector<double>> U_Sigma = multiply(U, Sigma);
    vector<vector<double>> Reconstructed_A = multiply(U_Sigma, VT);
    printMatrix(Reconstructed_A, "Reconstructed Matrix (U * Sigma * V^T) - Should equal A");
}

int main() {
    cout << "--- Quant Risk Engine: Singular Value Decomposition ---\n\n";

    // Financial Context: A highly collinear covariance matrix fragment.
    // Standard inversion would fail here, but SVD will isolate the core factor.
    vector<vector<double>> A = {
        {4.0, 2.0},
        {2.0, 1.0}
    };

    cout << "Note: In a production institutional environment, N-dimensional SVD is\n";
    cout << "typically delegated to hardware-optimized libraries like Intel MKL or LAPACK.\n";
    cout << "This represents the underlying mathematics.\n\n";

    try {
        printMatrix(A, "Original Matrix (A)");
        computeSVD2x2(A);
    } catch (const exception& e) {
        cerr << "Model Error: " << e.what() << "\n";
    }

    return 0;
}