#include "Point2D.h"
#include <cmath>

Point2D::Point2D(double x, double y) {
    this->x = x;
    this->y = y;
}

// Calcula la distancia entre dos puntos
double Point2D::distance(const Point2D &a, const Point2D &b) {
    double dx = a.x - b.x;
    double dy = a.y - b.y;
    return sqrt(dx * dx + dy * dy);
}

bool operator==(const Point2D &a, const Point2D &b) {
    return (a.x == b.x && a.y == b.y);
}

bool operator!=(const Point2D &a, const Point2D &b) {
    return !(a == b);  // Reutiliza el operador ==
}
