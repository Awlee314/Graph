all: graph

graph: tinyexpr.o graph.o
	g++ graph.o tinyexpr.o -o graph -L"C:\Users\my_user\OneDrive\Documents\sfml\SFML-2.6.1-windows-gcc-13.1.0-mingw-64-bit\SFML-2.6.1\lib" -lsfml-graphics -lsfml-window -lsfml-system

tinyexpr.o: tinyexpr.c
	gcc -c tinyexpr.c

graph.o: graph.cpp
	g++ -c graph.cpp -I"C:\Users\my_user\OneDrive\Documents\sfml\SFML-2.6.1-windows-gcc-13.1.0-mingw-64-bit\SFML-2.6.1\include"

clean:
	rm -f graph *.o

