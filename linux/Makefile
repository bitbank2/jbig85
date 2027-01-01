CFLAGS=-c -Wall -O2 -ggdb -D__LINUX__ -I../src
LIBS = -lm -lpthread

all: libjbig85.a

libjbig85.a: jbig85.o jbig_ar.o
	ar -rc libjbig85.a jbig85.o jbig_ar.o ;\
	sudo cp libjbig85.a /usr/local/lib ;\
	sudo cp ../src/jbig_ar.h /usr/local/include ;\
	sudo cp ../src/jbig85.h /usr/local/include

jbig85.o: ../src/jbig85.c ../src/jbig85.h ../src/jbig_ar.h
	$(CC) $(CFLAGS) ../src/jbig85.c

jbig_ar.o: ../src/jbig_ar.c ../src/jbig85.h ../src/jbig_ar.h
	$(CC) $(CFLAGS) ../src/jbig_ar.c

clean:
	rm *.o libjbig85.a
