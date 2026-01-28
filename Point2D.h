#ifndef POINT2D_H
#define POINT2D_H

#include <ostream>

class Point2D{
	public:
		double x;
		double y;

		Point2D(double x=0, double y=0);
		static double distance(const Point2D &a, const Point2D &b); 
		//Esto calculará la distancia entre a y b.
		friend bool operator==(const Point2D &a, const Point2D &b);
		friend bool operator!=(const Point2D &a, const Point2D &b);
		//comprueba si dos puntos son iguales o diferentes
		friend std::ostream& operator<<(std::ostream &out, const Point2D &p){
			out << "(" << p.x << ", " << p.y << ")";
			return out;
		}
};
#endif
