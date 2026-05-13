LIB_PATHS= -L/usr/X11R6/lib -L/usr/lib

HDR_PATHS= \
-I/usr/X11R6/include \
-I./imgui \
-I./imgui/backends

LIBS=-lglut -lGLU -lGL -lm -L/usr/X11/lib

CFLAGS=$(HDR_PATHS) -Wno-deprecated

CC=g++

SRCS = $(wildcard *.cc)

SRCS += \
imgui/imgui.cpp \
imgui/imgui_draw.cpp \
imgui/imgui_tables.cpp \
imgui/imgui_widgets.cpp \
imgui/backends/imgui_impl_glut.cpp \
imgui/backends/imgui_impl_opengl2.cpp

OBJECTS = $(SRCS:.cpp=.o)
OBJECTS := $(OBJECTS:.cc=.o)

ok : OpenGL

OpenGL: $(OBJECTS)
	$(CC) $(OBJECTS) -o OpenGL $(LIB_PATHS) $(LIBS)

%.o: %.cpp
	$(CC) -c -O3 $(CFLAGS) $< -o $@

%.o: %.cc
	$(CC) -c -O3 $(CFLAGS) $< -o $@

clean :
	rm -f OpenGL
	find . -name "*.o" -delete

delete :
	rm -f *.h~ *.cc~ *.cpp~