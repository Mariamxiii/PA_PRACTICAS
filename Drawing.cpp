#include "Drawing.h"
#include "ListArray.h"
#include "Circle.h"
#include "Square.h"
#include "Rectangle.h"
#include "List.h"
#include <iostream>

// Constructor - reserva memoria dinámica para el atributo shapes
Drawing::Drawing() {
    // Usamos ListArray como implementación de List
    // Puedes cambiar a ListLinked si prefieres
    shapes = new ListArray<Shape*>();
}

// Destructor - libera la memoria dinámica reservada por shapes
Drawing::~Drawing() {
    // Primero eliminar todas las figuras
    for (int i = 0; i < shapes->size(); i++) {
        delete shapes->get(i);
    }
    // Luego eliminar la lista
    delete shapes;
}

// Añade la figura shape al frente del dibujo
void Drawing::add_front(Shape* shape) {
    shapes->prepend(shape);
}

// Añade la figura shape al fondo del dibujo
void Drawing::add_back(Shape* shape) {
    shapes->append(shape);
}

// Muestra por pantalla información de todas las figuras del dibujo
void Drawing::print_all() {
    std::cout << "Drawing contains " << shapes->size() << " shapes:" << std::endl;
    for (int i = 0; i < shapes->size(); i++) {
        Shape* shape = shapes->get(i);
        shape->print();
    }
}

// Devuelve el área ocupada por todos los círculos presentes en el dibujo
double Drawing::get_area_all_circles() {
    double total_area = 0.0;
    
    for (int i = 0; i < shapes->size(); i++) {
        Shape* shape = shapes->get(i);
        
        // Intentar hacer dynamic_cast a Circle*
        Circle* circle = dynamic_cast<Circle*>(shape);
        
        // Si el cast funciona, es un círculo
        if (circle != nullptr) {
            total_area += circle->area();
        }
    }
    
    return total_area;
}

// Mueve todos los cuadrados del dibujo, aplicando los incrementos de X e Y proporcionados
void Drawing::move_squares(double incX, double incY) {
    for (int i = 0; i < shapes->size(); i++) {
        Shape* shape = shapes->get(i);
        
        // Intentar hacer dynamic_cast a Square*
        Square* square = dynamic_cast<Square*>(shape);
        
        // Si el cast funciona, es un cuadrado
        if (square != nullptr) {
            square->translate(incX, incY);
        }
    }
}
