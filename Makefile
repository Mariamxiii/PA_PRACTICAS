.SUFFIXES: .cpp .h .o
.cpp.o: ; g++ -c $*.cpp

bin/testListArray: testListArray.cpp ListArray.h List.h
	mkdir -p bin
	g++ -std=c++11 -o bin/testListArray testListArray.cpp 
test1: 
	./bin/testListArray

test2: 
	./bin/testNode

bin/testNode: testNode.cpp Node.h
	mkdir -p bin
	g++ -o bin/testNode testNode.cpp Node.h

bin/testListLinked: testListLinked.cpp ListLinked.h
	mkdir -p bin
	g++ -o bin/testListLinked testListLinked.cpp ListLinked.h

test3: 
	./bin/testListLinked

bin/testPoint2D: testPoint2D.cpp Point2D.o
	g++ -c testPoint2D.cpp
	mkdir -p bin
	g++ -o bin/testPoint2D testPoint2D.o Point2D.o

Shape.o: Shape.cpp Shape.h
	g++ -c Shape.cpp


clean:
	rm -r *.o *.gch bin

Point2D.o: Point2D.cpp Point2D.h
	g++ -c Point2D.cpp
Circle.o: Circle.cpp Circle.o
	g++ -c Circle.cpp


bin/testCircle: testCircle.cpp Circle.cpp Shape.cpp Point2D.cpp Circle.h Shape.h Point2D.h
	g++ -c testCircle.cpp
	mkdir -p bin
	g++ -o bin/testCircle testCircle.cpp Circle.cpp Shape.cpp Point2D.cpp
bin/testRectangle: testRectangle.cpp Rectangle.cpp Shape.cpp Point2D.cpp Rectangle.h Shape.h Point2D.h
	g++ -c testRectangle.cpp
	mkdir -p bin
	g++ -o bin/testRectangle testRectangle.cpp Rectangle.cpp Shape.cpp Point2D.cpp


bin/testSquare: testSquare.cpp Square.cpp Rectangle.cpp Shape.cpp Point2D.cpp Square.h Rectangle.h Shape.h Point2D.h
	mkdir -p bin
	g++ -o bin/testSquare testSquare.cpp Square.cpp Rectangle.cpp Shape.cpp Point2D.cpp

bin/testDrawing: testDrawing.cpp Drawing.cpp Drawing.h Square.cpp Square.h Rectangle.cpp Rectangle.h Circle.cpp Circle.h Shape.cpp Shape.h Point2D.cpp Point2D.h List.h
	g++ -c testDrawing.cpp
	mkdir -p bin
	g++ -o bin/testDrawing testDrawing.cpp Drawing.cpp Square.cpp Rectangle.cpp Circle.cpp Shape.cpp Point2D.cpp List.h
