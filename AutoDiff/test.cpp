#include <iostream>
#include <iomanip>
#include "AutoDiff.h"

int main() {
    std::cout << "--- Test 1: Polynomial x^5 ---" << std::endl;
    AutoDiff x = AutoDiff::Var();
    AutoDiff f = pow(x, 5.0); 
    
    double val = 1.0;
    std::cout << "f(1)   = " << f(val) << std::endl;
    std::cout << "f'(1)  = " << f.derive(1)(val) << std::endl;
    std::cout << "f''(1) = " << f.derive(2)(val) << std::endl;
    std::cout << "f'''(1)= " << f.derive(3)(val) << std::endl;
    std::cout << "f(4)(1)= " << f.derive(4)(val) << std::endl;
    std::cout << "f(5)(1)= " << f.derive(5)(val) << " (Expected: 120)" << std::endl;
    std::cout << "f(6)(1)= " << f.derive(6)(val) << " (Expected: 0)" << std::endl;

    std::cout << "\n--- Test 2: Exponential e^x ---" << std::endl;
    AutoDiff g = exp(x);
    std::cout << "g(0)   = " << g(0) << " (Expected: 1)" << std::endl;
    std::cout << "g'(0)  = " << g.derive()(0) << " (Expected: 1)" << std::endl;
    std::cout << "g''(0) = " << g.derive(2)(0) << " (Expected: 1)" << std::endl;

    std::cout << "\n--- Test 3: Complex log(cos(x)) ---" << std::endl;
    AutoDiff h = log(cos(x));
    double pi_4 = 3.1415926535 / 4.0;
    
    std::cout << "h(pi/4)  = " << h(pi_4) << " (approx ln(0.707) = -0.346)" << std::endl;
    std::cout << "h'(pi/4) = " << h.derive()(pi_4) << " (Expected -tan(pi/4) = -1)" << std::endl;

    return 0;
}