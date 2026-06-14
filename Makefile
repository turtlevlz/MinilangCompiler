CXX = g++

SRCS = src/lexer.cpp \
	   src/parser.cpp \
	   src/error.cpp \
	   src/ir.cpp \
	   src/ast.cpp \
	   src/main.cpp

OBJS = $(SRCS:.cpp=.o)

TARGET = compiler

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET)

%.o: %.cpp
	$(CXX) -c $< -o $@

clean:
	rm -f src/*.o $(TARGET)
