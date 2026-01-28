#include "BrazoRobotico.h"
#include <iostream>

//Aqui distinguiremos los objetos creados en la clase 
//de los parametros recibidos del robot
BrazoRobotico::BrazoRobotico(double x, double y, double z){
	this->x = x;
	this->y = y;
	this->z = z;
	sujetando=false;
}

//Estas funciones consultan ("const") la posicion y el estado del robot
double BrazoRobotico::getX() const{
	return x;
}
double BrazoRobotico::getY() const{
	return y;
}
double BrazoRobotico::getZ() const{
	return z;
}
bool  BrazoRobotico::estaSujetando() const{
	return sujetando;
}

//ahora pasaremos a desarrollar las funciones que cambiarán el estado del robot
//Al ser una transición de estado, tiene sentido que pongo que el robot ya tiene algo
//En cambio si fuera un estado inicial, estaría incorrecto, si esta función es cierta,
//el robot nos dirá que si que está agarrando algo

void BrazoRobotico::coger(){
	sujetando = true;
}
void BrazoRobotico::soltar(){
	sujetando = false;
}

//Aqui no desplazamos tecnicamente, simplemente reasignamos una posición
//es como si dijeramos "el brazo ahora está aquí".
void BrazoRobotico::mover(double x, double y, double z){
	this->x = x;
	this->y = y;
	this->z = z;
}

//Aquí ya hemos definido las funciones que declaramos previamente en el ".h".
//No se pide que esto muestre nada por pantalla, simplemente son las herramientas 
//que usaremos mas adelante en el "main.cpp".


















