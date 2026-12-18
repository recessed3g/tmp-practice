#include <iostream>
#include "MathLib.h"

int main() {
    int a, b;
    std::cout << "Enter two integers: ";
    if (!(std::cin >> a >> b)) {
        std::cerr << "Invalid input\n";
        return 1;
    }

    std::cout << a << " + " << b << " = " << add(a, b) << '\n';
    return 0;
}
