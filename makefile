LIB_PATHS= -L/usr/X11R6/lib -L/usr/lib
HDR_PATHS= -I/usr/X11R6/include
LIBS=-lglut -lGLU -lGL -lm -L/usr/X11/lib

CFLAGS=$(HDR_PATHS) -Wno-deprecated
CC=g++

SRCS = $(wildcard *.cc)
OBJECTS = $(SRCS:.cc=.o)

ok : OpenGL

.cc.o:
	$(CC) -c -O3 $(CFLAGS) $<

OpenGL: $(OBJECTS)
	$(CC) $(OBJECTS) -o OpenGL $(LIB_PATHS) $(LIBS)

clean :
	rm -f *.o

delete :
	rm -f *.h~ *.cc~
