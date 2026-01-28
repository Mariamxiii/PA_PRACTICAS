#include "Circle.h"
#include <cmath>
#include <iostream>
#include <stdexcept>

// Constructor por defecto
Circle::Circle() : Shape() {
    center = Point2D(0, 0);
    radius = 1.0;
}

// Constructor con parámetros
Circle::Circle(std::string color, Point2D center, double radius) : Shape(color) {
    this->center = center;
    set_radius(radius);
}

// Getter del centro
Point2D Circle::get_center() const {
    return center;
}

// Setter del centro
void Circle::set_center(Point2D p) {
    center = p;
}

// Getter del radio
double Circle::get_radius() const {
    return radius;
}

// Setter del radio
void Circle::set_radius(double r) {
    if (r <= 0) {
        throw std::invalid_argument("Radius must be positive");
    }
    radius = r;
}

// Implementación de área (sobrescritura)
double Circle::area() const {
    return M_PI * radius * radius;
}

// Implementación de perímetro (sobrescritura)
double Circle::perimeter() const {
    return 2 * M_PI * radius;
}

// Implementación de translate (sobrescritura)
void Circle::translate(double incX, double incY) {
    center.x += incX;
    center.y += incY;
}

// Implementación de print (sobrescritura)
void Circle::print() {
    std::cout << "Circle: center = " << center 
              << ", radius = " << radius 
              << ", color = " << get_color() << std::endl;
}
