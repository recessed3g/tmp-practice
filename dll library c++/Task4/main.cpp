#include <windows.h>
#include <iostream>
#include <limits>

using RectangleAreaFunction = double (*)(double, double);
using CircleAreaFunction = double (*)(double);

int main() {
    HMODULE library = LoadLibraryA("Geometry.dll");
    if (!library) {
        std::cerr << "Error: cannot load Geometry.dll\n";
        return 1;
    }

    auto rectangle_area = reinterpret_cast<RectangleAreaFunction>(
        GetProcAddress(library, "rectangle_area"));
    auto circle_area = reinterpret_cast<CircleAreaFunction>(
        GetProcAddress(library, "circle_area"));

    if (!rectangle_area || !circle_area) {
        std::cerr << "Error: required function not found\n";
        FreeLibrary(library);
        return 1;
    }

    int choice;
    std::cout << "1 - Rectangle area\n2 - Circle area\nChoice: ";
    if (!(std::cin >> choice)) {
        std::cerr << "Invalid input\n";
        FreeLibrary(library);
        return 1;
    }

    double result = 0.0;
    if (choice == 1) {
        double width, height;
        std::cout << "Width and height: ";
        if (!(std::cin >> width >> height)) {
            std::cerr << "Invalid numeric input\n";
            FreeLibrary(library);
            return 1;
        }
        if (width < 0 || height < 0) {
            std::cerr << "Dimensions cannot be negative\n";
            FreeLibrary(library);
            return 1;
        }
        result = rectangle_area(width, height);
    } else if (choice == 2) {
        double radius;
        std::cout << "Radius: ";
        if (!(std::cin >> radius)) {
            std::cerr << "Invalid numeric input\n";
            FreeLibrary(library);
            return 1;
        }
        if (radius < 0) {
            std::cerr << "Radius cannot be negative\n";
            FreeLibrary(library);
            return 1;
        }
        result = circle_area(radius);
    } else {
        std::cerr << "Unknown choice\n";
        FreeLibrary(library);
        return 1;
    }

    std::cout << "Area: " << result << '\n';
    FreeLibrary(library);
    return 0;
}
