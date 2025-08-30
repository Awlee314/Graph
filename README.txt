Created by Oliver Jones on August 10th, 2024


Below are instructions for setting up SFML to utilize graph.cpp.

Inside this folder a makefile, font file, tinyexpr.h, and tinyexpr.c (parsing library) have been included alongside the graph.cpp file.
These additional files will ease the setup required to run graph.cpp.

1. Ensure MinGW version 13.1.0 is installed in order to run SFML.

2. Next, download SFML and ensure the .dll files are included in the same location as the included files.

3. Alter the included makefile so that the two file paths next to -L and -I are correct. The -L path should be to the \lib folder in SFML and -I goes to \include.
See the filepath in the makefile for an example of what your path may look like.

4. Use the makefile to compile and link the files and then use "./graph" to run the program!


