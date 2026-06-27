#include <iostream>
#include <cmath>

int main() {
    // 1. Set up our arrays
    double weights[3] = {0.4, 0.3, 0.3};
    double returns[3] = {0.02, -0.01, 0.05};
    
    // 2. Set up our tracking variable
    double portfolio_return = 0.0;

    // 3. Run the math loop
    for (int i = 0; i < 3; i++) {
        portfolio_return = portfolio_return + (weights[i] * returns[i]);
    }

    // 4. Print our output
    std::cout << "Calculated Portfolio Return: " << portfolio_return * 100 << "%" << std::endl;

    // 5. Run our absolute value check for orthogonality
    if (std::abs(portfolio_return) < 0.00001) {
        std::cout << "Status: Strategy is Orthogonal (Market Neutral)!" << std::endl;
    } else {
        std::cout << "Status: Strategy is Correlated to the market." << std::endl;
    }

    return 0;
}