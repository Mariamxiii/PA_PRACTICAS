#ifndef SQUARE_H
#define SQUARE_H

#include <string>
#include "Point2D.h"
#include "Rectangle.h"

class Square : public Rectangle {
    private:
        // Método estático para validar si 4 puntos forman un cuadrado válido
        static bool check(Point2D* vertices);
        
    public:
        // Constructores
        Square();
        Square(std::string color, Point2D* vertices);
        
        // Setter de vértices (sobrescribe el de Rectangle)
        void set_vertices(Point2D* vertices);
        
        // Operador de salida
        friend std::ostream& operator<<(std::ostream &out, const Square &square) {
            out << "Square: vertices = [" << square[0] << ", " << square[1] 
                << ", " << square[2] << ", " << square[3] 
                << "], color = " << square.get_color();
            return out;
        }
        
        // NOTA: print() se hereda de Rectangle, pero podemos reutilizar operator<<
        // para evitar duplicación de código
};

#endif
