#include <iostream>

int main() {
    // 1. Set up a 2D array (Matrix) representing 2 assets over 3 days
    // The first bracket [2] is the number of rows (Assets)
    // The second bracket [3] is the number of columns (Days)
    double historical_returns[2][3] = {
        {0.02, -0.01, 0.05}, // Asset 1 Returns
        {0.01, 0.03, -0.02}  // Asset 2 Returns
    };

    // 2. Use nested loops to read and print the matrix
    std::cout << "Historical Asset Returns Matrix:" << std::endl;
    
    for (int i = 0; i < 2; i++) { // Loops through the rows (Assets)
        std::cout << "Asset " << i + 1 << ": ";
        
        for (int j = 0; j < 3; j++) { // Loops through the columns (Days)
            std::cout << historical_returns[i][j] << "  ";
        }
        std::cout << std::endl;
    }

    return 0;
}