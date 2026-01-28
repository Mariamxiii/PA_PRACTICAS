#ifndef RECTANGLE_H
#define RECTANGLE_H

#include <string>
#include "Point2D.h"
#include "Shape.h"

class Rectangle : public Shape {
    private:
        Point2D* vs;  // Array de 4 vértices

    public:
        static const int N_VERTICES = 4;

        // Método estático para validar si 4 puntos forman un rectángulo válido
        static bool check(Point2D* vertices);

        // Constructores
        Rectangle();
        Rectangle(std::string color, Point2D* vertices);
        Rectangle(const Rectangle &r);

        // Destructor
        ~Rectangle();

        // Getters y setters
        Point2D get_vertex(int ind) const;
        Point2D operator[](int ind) const;
        void set_vertices(Point2D* vertices);

        // Sobrescritura de métodos virtuales de Shape
        double area() const override;
        double perimeter() const override;
        void translate(double incX, double incY) override;
        void print() override;

        // Operador de asignación
        Rectangle& operator=(const Rectangle &r);

        // Operador de salida
        friend std::ostream& operator<<(std::ostream &out, const Rectangle &r) {
            out << "Rectangle: vertices = [" << r.vs[0] << ", " << r.vs[1]
                << ", " << r.vs[2] << ", " << r.vs[3]
                << "], color = " << r.get_color();
            return out;
        }
};

#endif
