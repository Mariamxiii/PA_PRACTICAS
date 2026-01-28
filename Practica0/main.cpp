#include "BrazoRobotico.h"
#include <iostream> //Para que podamos ver cosas por pantalla
using namespace std;

int main(){
	//Definireos el estado inicial del robot
	BrazoRobotico robot(0.0, 0.0, 0.0);
	//Hemos creado una variable robot que pertenece a la clase. No lo pone
	//pero el estado de sujetando se inicia en "false".
	//Pasaremos a preguntarle al robot su estado
	cout << "Posición inicial: ("
		<< robot.getX() << ", "
		<< robot.getY() << ", "
		<< robot.getZ() << ") "<< endl;
	cout << "¿Está sujetando algo? "<< robot.estaSujetando() << endl;
	//La función "estaSujetando()" devolverá 0 (false), si no esttá sujetando
	//y 1 (true) en caso contrario.
	robot.coger();
	cout << "¿Está sujetando algo? " << robot.estaSujetando() << endl;
	robot.mover(1.5, 2.0, 3.0);
	cout << "Nueva posición: "
		<< robot.getX() << ", "
		<< robot.getY() << ", "
		<< robot.getZ() << ")"<< endl;
	robot.soltar();
	cout << "¿Está sujetamdo algo? "
		<< robot.estaSujetando() << endl;
	return 0;
}



