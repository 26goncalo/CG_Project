# Compilador e flags
CXX      = g++
CXXFLAGS = -Wall -Wextra -std=c++11 -Iinclude

# Lista de ficheiros fonte e o executável alvo
SOURCES  = main.cpp primitives.cpp filewriter.cpp utils.cpp parse_bezier.cpp
OBJECTS  = $(SOURCES:.cpp=.o)
TARGET   = generator

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

clean:
	rm -f $(TARGET) $(OBJECTS)