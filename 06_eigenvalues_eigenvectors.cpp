#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>
#include <stdexcept>

using namespace std;

// Helper function to calculate the dot product of two vectors
double dotProduct(const vector<double>& v1, const vector<double>& v2) {
    double sum = 0.0;
    for (size_t i = 0; i < v1.size(); ++i) {
        sum += v1[i] * v2[i];
    }
    return sum;
}

// Helper function to multiply a Matrix by a Vector
vector<double> multiplyMatrixVector(const vector<vector<double>>& A, const vector<double>& v) {
    int n = A.size();
    vector<double> result(n, 0.0);
    for (int i = 0; i < n; ++i) {
        result[i] = dotProduct(A[i], v);
    }
    return result;
}

// Helper function to calculate the Euclidean norm (magnitude) of a vector
double calculateNorm(const vector<double>& v) {
    double sumSq = 0.0;
    for (double val : v) {
        sumSq += val * val;
    }
    return sqrt(sumSq);
}

// Power Iteration Algorithm to find the Dominant Eigenvalue and Eigenvector
// Returns a pair: {Eigenvalue, Eigenvector}
pair<double, vector<double>> powerIteration(const vector<vector<double>>& A, int max_iterations = 1000, double tolerance = 1e-9) {
    int n = A.size();
    if (n == 0 || A[0].size() != n) {
        throw invalid_argument("Matrix must be square.");
    }

    // 1. Initialize a random guess vector (usually just ones)
    vector<double> v(n, 1.0);
    double eigenvalue = 0.0;
    double prev_eigenvalue = 0.0;

    for (int iter = 0; iter < max_iterations; ++iter) {
        // 2. Multiply A * v
        vector<double> v_next = multiplyMatrixVector(A, v);

        // 3. Normalize the new vector to prevent overflow
        // We use the Euclidean norm for stability
        double norm = calculateNorm(v_next);
        for (int i = 0; i < n; ++i) {
            v_next[i] /= norm;
        }

        // 4. Approximate the eigenvalue using the Rayleigh Quotient: (v^T * A * v) / (v^T * v)
        // Since v is normalized, the denominator is 1.
        vector<double> Av = multiplyMatrixVector(A, v_next);
        eigenvalue = dotProduct(v_next, Av);

        // 5. Check for convergence
        if (abs(eigenvalue - prev_eigenvalue) < tolerance) {
            return {eigenvalue, v_next};
        }

        prev_eigenvalue = eigenvalue;
        v = v_next; // Update vector for next iteration
    }

    throw runtime_error("Power Iteration did not converge within the maximum number of iterations.");
}

// Print vector utility
void printVector(const vector<double>& v) {
    cout << "[ ";
    for (double val : v) {
        cout << fixed << setprecision(4) << val << " ";
    }
    cout << "]\n";
}

int main() {
    cout << "--- Quant Risk Engine: Power Iteration for PCA ---\n\n";

    // Financial Context: Covariance Matrix of 3 Asset Returns
    // This matrix represents how three assets move together.
    vector<vector<double>> covariance_matrix = {
        {0.04, 0.02, 0.01},
        {0.02, 0.09, 0.04},
        {0.01, 0.04, 0.05}
    };

    try {
        // Run Power Iteration to find the First Principal Component
        pair<double, vector<double>> result = powerIteration(covariance_matrix);
        
        double dominant_eigenvalue = result.first;
        vector<double> principal_eigenvector = result.second;

        cout << "System Solved Successfully.\n\n";
        
        cout << "Dominant Eigenvalue (Variance Explained by PC1):\n";
        cout << fixed << setprecision(6) << dominant_eigenvalue << "\n\n";

        cout << "Dominant Eigenvector (Direction of the Primary Risk Factor):\n";
        printVector(principal_eigenvector);
        
        cout << "\nInterpretation: The eigenvector shows the weights of the synthetic\n";
        cout << "portfolio that captures the most market movement from the covariance matrix.\n";

    } catch (const exception& e) {
        cerr << "Model Error: " << e.what() << "\n";
    }

    return 0;
}