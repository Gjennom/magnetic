CC = g++ -std=c++17
LDFLAGS = -lraylib

TARGET = magnetic.exe
SRC = magnetic.cpp magnetic_functions.cpp
OBJ = $(SRC:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) -o $(TARGET) $(OBJ) $(LDFLAGS)

%.o: %.cpp magnetic.h
	$(CC) -c $< -o $@

clean:
	rm -f $(TARGET) $(OBJ)
