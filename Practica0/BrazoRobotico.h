#ifndef BRAZOROBOTICO_H
#define BRAZOROBOTICO_H

class BrazoRobotico {
	
	private:
	double x, y, z;
	bool sujetando;

	public: 

	//Función clave
	BrazoRobotico(double x, double y, double z);

	//Estos son metodos consultores, 
	//solo para poder revisar el estado del robot (posiciones y herramienta)
	double getX() const;
	double getY() const;
	double getZ() const;
	bool estaSujetando() const;
	
	//Aquí estan las funciones que me pide el ejercicio
	void coger();
	void soltar();
	void mover(double, double, double);
};
#endif
//Al ser una clase y no una función, hay que acabarla con un ";" y con un "endif".


