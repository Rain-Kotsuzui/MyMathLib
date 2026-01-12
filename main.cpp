#include <iostream>
#include <AutoDiff.h>
int main() {
    AutoDiff x = AutoDiff::Var();
    AutoDiff f = pow(x, 5.0); 
    
    double val = 1.0;
    // x^5 -> 5x^4 -> 20x^3 -> 60x^2 -> 120x -> 120 -> 0
    // at x=1, results should be coefficients
    std::cout << "f(1)   = " << f(val) << std::endl;
    std::cout << "f'(1)  = " << f.derive(1)(val) << std::endl;
    std::cout << "f''(1) = " << f.derive(2)(val) << std::endl;
    std::cout << "f'''(1)= " << f.derive(3)(val) << std::endl;
    std::cout << "f(4)(1)= " << f.derive(4)(val) << std::endl;
    std::cout << "f(5)(1)= " << f.derive(5)(val) << " (Expected: 120)" << std::endl;
    std::cout << "f(6)(1)= " << f.derive(6)(val) << " (Expected: 0)" << std::endl;
    
    std::cout << "Test" << std::endl;
}