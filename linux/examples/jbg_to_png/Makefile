CFLAGS=-c -Wall -O2 -D__LINUX__
LIBS = -lPNGenc -ljbig85 -lm -lpthread

all: jbg_to_png

jbg_to_png: main.o
	$(CC) main.o $(LIBS) -o jbg_to_png

main.o: main.cpp
	$(CXX) $(CFLAGS) main.cpp

clean:
	rm *.o jbg_to_png
