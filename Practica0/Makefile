.SUFFIXES: .cpp .h .o
.cpp.o: ; g++ -c $*.cpp

all: BrazoRobotico

BrazoRobotico.o: BrazoRobotico.cpp BrazoRobotico.h

main.o: main.cpp BrazoRobotico.h

BrazoRobotico: main.o BrazoRobotico.o 
	g++ -o BrazoRobotico main.o BrazoRobotico.o

clean: 
	rm -f *.o BrazoRobotico 

test: all
	./BrazoRobotico
