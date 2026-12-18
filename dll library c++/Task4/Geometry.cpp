#include "Geometry.h"

constexpr double PI = 3.14159265358979323846;

double rectangle_area(double width, double height) {
    if (width < 0.0 || height < 0.0) return -1.0;
    return width * height;
}

double circle_area(double radius) {
    if (radius < 0.0) return -1.0;
    return PI * radius * radius;
}
