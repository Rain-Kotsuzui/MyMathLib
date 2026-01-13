#include "AutoDiff.h"
#include <iostream>

int main()
{
    Var(x, 2.0);
    Var(y, 3.0);
    Var(z, 4.0);
    std::cout << "x = " << x.eval() << ", y = " << y.eval() <<", z = "<<z.eval()<< std::endl;

    auto f = pow(x, 2.0) * y + sin(x) + log(x * y * z);

    std::cout << "f(x, y, z) = " << f.eval() << std::endl;

    AutoDiff df_dx = f.derive(x);
    std::cout << "df/dx at (2.0, 3.0, 4.0) = " << df_dx.eval() << std::endl;

    AutoDiff df_dy = f.derive(y);
    std::cout << "df/dy at (2.0, 3.0,4.0) = " << df_dy.eval() << std::endl;
    AutoDiff d2f_dxdy = f.derive(y).derive(x);
    std::cout << "d2f/dxdy at (2.0, 3.0,4.0) = " << d2f_dxdy.eval() << std::endl;
    x.set_value(1.0);

    std::cout << "\nAfter setting x = 1.0:" << std::endl;
    std::cout << "f(x, y, z) = " << f.eval() << std::endl;
    std::cout << "df/dx at (1.0, 3.0, 4.0) = " << df_dx.eval() << std::endl;

    f = pow(x,3.0);
    std::cout << "\nf(x) = exp(x), at x = 1.0: f = " << f.eval() << std::endl;
    std::cout << "dnf/dxn at x = 1.0 = " << f.derive(x,x,x).eval() << std::endl;

    x.set_value(1.0);
    y.set_value(1.0);
    z.set_value(1.0);
    f = pow(x, 3.0) + 2 * pow(y, 3.0) + 3 * pow(z, 3.0);
    std::cout << "\nf(x) = " << f.eval() << std::endl;
    std::cout << "dnf/dxn at x = 1.0 = " << f.derive(x, 3).eval() << std::endl;


    return 0;
}