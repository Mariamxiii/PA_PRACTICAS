#include "Square.h"
#include <cmath>
#include <stdexcept>

// Método estático para verificar si 4 puntos forman un cuadrado válido
bool Square::check(Point2D* vertices) {
    // Un cuadrado debe ser primero un rectángulo válido
    if (!Rectangle::check(vertices)) {
        return false;
    }
    
    // Además, todos los lados deben ser iguales
    double d01 = Point2D::distance(vertices[0], vertices[1]);
    double d12 = Point2D::distance(vertices[1], vertices[2]);
    double d23 = Point2D::distance(vertices[2], vertices[3]);
    double d30 = Point2D::distance(vertices[3], vertices[0]);
    
    // Verificar que los 4 lados sean iguales
    const double epsilon = 1e-6;
    if (std::abs(d01 - d12) < epsilon && 
        std::abs(d12 - d23) < epsilon && 
        std::abs(d23 - d30) < epsilon) {
        return true;
    }
    
    // Probar otra configuración de lados
    if (std::abs(d01 - d23) < epsilon && 
        std::abs(d12 - d30) < epsilon &&
        std::abs(d01 - d12) < epsilon) {
        return true;
    }
    
    return false;
}

// Constructor por defecto
// Crea un cuadrado con color por defecto y vértices v0=(-1,1), v1=(1,1), v2=(1,-1), v3=(-1,-1)
Square::Square() : Rectangle() {
    Point2D vertices[4];
    vertices[0] = Point2D(-1, 1);
    vertices[1] = Point2D(1, 1);
    vertices[2] = Point2D(1, -1);
    vertices[3] = Point2D(-1, -1);
    Rectangle::set_vertices(vertices);
}

// Constructor con color y vértices
Square::Square(std::string color, Point2D* vertices) : Rectangle(color, vertices) {
    if (!check(vertices)) {
        throw std::invalid_argument("Invalid square vertices");
    }
}

// Setter de vértices (sobrescribe el de Rectangle para validar que sea un cuadrado)
void Square::set_vertices(Point2D* vertices) {
    if (!check(vertices)) {
        throw std::invalid_argument("Invalid square vertices");
    }
    Rectangle::set_vertices(vertices);
}
