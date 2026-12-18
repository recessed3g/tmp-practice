#include <iostream>
#include <limits>
#include "MathLib.h"

int main() {
    int choice;
    do {
        std::cout << "\n1 - Addition\n2 - Subtraction\n3 - Multiplication\n"
                     "4 - Division\n5 - Modulo\n0 - Exit\nChoice: ";
        if (!(std::cin >> choice)) {
            std::cerr << "Invalid input\n";
            return 1;
        }
        if (choice == 0) break;
        if (choice < 1 || choice > 5) {
            std::cout << "Unknown operation\n";
            continue;
        }

        if (choice == 4) {
            double a, b;
            std::cout << "Enter two numbers: ";
            if (!(std::cin >> a >> b)) return 1;
            if (b == 0.0) {
                std::cout << "Error: division by zero\n";
            } else {
                std::cout << "Result: " << divide(a, b) << '\n';
            }
        } else {
            int a, b;
            std::cout << "Enter two integers: ";
            if (!(std::cin >> a >> b)) return 1;
            if ((choice == 5) && b == 0) {
                std::cout << "Error: modulo by zero\n";
                continue;
            }
            switch (choice) {
                case 1: std::cout << "Result: " << add(a, b) << '\n'; break;
                case 2: std::cout << "Result: " << subtract(a, b) << '\n'; break;
                case 3: std::cout << "Result: " << multiply(a, b) << '\n'; break;
                case 5: std::cout << "Result: " << modulo(a, b) << '\n'; break;
            }
        }
    } while (true);
    return 0;
}
