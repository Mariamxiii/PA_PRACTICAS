#include "Shape.h"
#include <stdexcept>

Shape::Shape() {
    color = "red";
}

Shape::~Shape() {
    // Implementación del destructor
}

Shape::Shape(std::string color) {
    set_color(color);
}

std::string Shape::get_color() const {
    return color;
}

void Shape::set_color(std::string c) {
    if (c == "red" || c == "blue" || c == "green") {
        color = c;
    } else {
        throw std::invalid_argument("Invalid color");
    }
}
