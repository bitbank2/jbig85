CFLAGS=-c -Wall -O2 -D__LINUX__
LIBS = -lPNGdec -ljbig85 -lm -lpthread

all: png_to_jbg

png_to_jbg: main.o
	$(CC) main.o $(LIBS) -o png_to_jbg

main.o: main.cpp
	$(CXX) $(CFLAGS) main.cpp

clean:
	rm *.o png_to_jbg
