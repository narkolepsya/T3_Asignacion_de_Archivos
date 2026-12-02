CXX = g++

INCLUDE = include

CXXFLAGS = -std=c++17 -Wall -Wextra -I$(INCLUDE)

LDLIBS = -lpthread

TARGET = main

SRCS = src/main.cpp \
       src/archivo.cpp \
       src/asignacion.cpp \
       src/disco.cpp \
       src/estadisticas.cpp \
       src/registro.cpp \
       src/simulacion.cpp \
       src/terminal.cpp

OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(TARGET) $(LDLIBS)

$(OBJS): $(wildcard $(INCLUDE)/*.h)

src/%.o: src/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(TARGET) $(OBJS)

.PHONY: all clean
