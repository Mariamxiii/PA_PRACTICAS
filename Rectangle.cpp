#include "Rectangle.h"
#include <cmath>
#include <stdexcept>
#include <iostream>

// Método estático para verificar si 4 puntos forman un rectángulo válido
bool Rectangle::check(Point2D* vertices) {
    // Un rectángulo válido tiene:
    // - 4 vértices distintos
    // - Lados opuestos iguales
    // - Ángulos rectos (90 grados)
    
    // Verificar que no haya vértices coincidentes
    for (int i = 0; i < N_VERTICES; i++) {
        for (int j = i + 1; j < N_VERTICES; j++) {
            if (vertices[i] == vertices[j]) {
                return false;
            }
        }
    }
    
    // Calcular las 6 distancias entre los 4 puntos
    double d01 = Point2D::distance(vertices[0], vertices[1]);
    double d02 = Point2D::distance(vertices[0], vertices[2]);
    double d03 = Point2D::distance(vertices[0], vertices[3]);
    double d12 = Point2D::distance(vertices[1], vertices[2]);
    double d13 = Point2D::distance(vertices[1], vertices[3]);
    double d23 = Point2D::distance(vertices[2], vertices[3]);
    
    // En un rectángulo, las dos diagonales deben ser iguales
    // y debe haber dos pares de lados iguales
    double diagonal1, diagonal2;
    double lado1, lado2, lado3, lado4;
    
    // Probar diferentes configuraciones
    // Configuración 1: diagonales 02 y 13
    if (std::abs(d02 - d13) < 1e-6) {
        diagonal1 = d02;
        diagonal2 = d13;
        lado1 = d01;
        lado2 = d12;
        lado3 = d03;
        lado4 = d23;
        
        if ((std::abs(lado1 - lado4) < 1e-6 && std::abs(lado2 - lado3) < 1e-6) ||
            (std::abs(lado1 - lado2) < 1e-6 && std::abs(lado3 - lado4) < 1e-6)) {
            return true;
        }
    }
    
    // Configuración 2: diagonales 01 y 23
    if (std::abs(d01 - d23) < 1e-6) {
        diagonal1 = d01;
        diagonal2 = d23;
        lado1 = d02;
        lado2 = d03;
        lado3 = d12;
        lado4 = d13;
        
        if ((std::abs(lado1 - lado4) < 1e-6 && std::abs(lado2 - lado3) < 1e-6) ||
            (std::abs(lado1 - lado2) < 1e-6 && std::abs(lado3 - lado4) < 1e-6)) {
            return true;
        }
    }
    
    // Configuración 3: diagonales 03 y 12
    if (std::abs(d03 - d12) < 1e-6) {
        diagonal1 = d03;
        diagonal2 = d12;
        lado1 = d01;
        lado2 = d02;
        lado3 = d13;
        lado4 = d23;
        
        if ((std::abs(lado1 - lado4) < 1e-6 && std::abs(lado2 - lado3) < 1e-6) ||
            (std::abs(lado1 - lado2) < 1e-6 && std::abs(lado3 - lado4) < 1e-6)) {
            return true;
        }
    }
    
    return false;
}

// Constructor por defecto
Rectangle::Rectangle() : Shape() {
    vs = new Point2D[N_VERTICES];
    vs[0] = Point2D(-1, 0.5);
    vs[1] = Point2D(1, 0.5);
    vs[2] = Point2D(1, -0.5);
    vs[3] = Point2D(-1, -0.5);
}

// Constructor con color y vértices
Rectangle::Rectangle(std::string color, Point2D* vertices) : Shape(color) {
    if (!check(vertices)) {
        throw std::invalid_argument("Invalid rectangle vertices");
    }
    vs = new Point2D[N_VERTICES];
    for (int i = 0; i < N_VERTICES; i++) {
        vs[i] = vertices[i];
    }
}

// Constructor de copia
Rectangle::Rectangle(const Rectangle &r) : Shape(r.get_color()) {
    vs = new Point2D[N_VERTICES];
    for (int i = 0; i < N_VERTICES; i++) {
        vs[i] = r.vs[i];
    }
}

// Destructor
Rectangle::~Rectangle() {
    delete[] vs;
}

// Getter de vértice
Point2D Rectangle::get_vertex(int ind) const {
    if (ind < 0 || ind >= N_VERTICES) {
        throw std::out_of_range("Invalid vertex index");
    }
    return vs[ind];
}

// Operador []
Point2D Rectangle::operator[](int ind) const {
    return get_vertex(ind);
}

// Setter de vértices
void Rectangle::set_vertices(Point2D* vertices) {
    if (!check(vertices)) {
        throw std::invalid_argument("Invalid rectangle vertices");
    }
    for (int i = 0; i < N_VERTICES; i++) {
        vs[i] = vertices[i];
    }
}

// Cálculo de área
double Rectangle::area() const {
    // Calcular área usando el producto vectorial
    // Área = |AB x AD| donde A, B, D son 3 vértices consecutivos
    double dx1 = vs[1].x - vs[0].x;
    double dy1 = vs[1].y - vs[0].y;
    double dx2 = vs[3].x - vs[0].x;
    double dy2 = vs[3].y - vs[0].y;
    
    return std::abs(dx1 * dy2 - dx2 * dy1);
}

// Cálculo de perímetro
double Rectangle::perimeter() const {
    double sum = 0;
    for (int i = 0; i < N_VERTICES; i++) {
        sum += Point2D::distance(vs[i], vs[(i + 1) % N_VERTICES]);
    }
    return sum;
}

// Traslación
void Rectangle::translate(double incX, double incY) {
    for (int i = 0; i < N_VERTICES; i++) {
        vs[i].x += incX;
        vs[i].y += incY;
    }
}

// Imprimir
void Rectangle::print() {
    std::cout << *this << std::endl;
}

// Operador de asignación
Rectangle& Rectangle::operator=(const Rectangle &r) {
    if (this != &r) {
        Shape::set_color(r.get_color());
        for (int i = 0; i < N_VERTICES; i++) {
            vs[i] = r.vs[i];
        }
    }
    return *this;
}
