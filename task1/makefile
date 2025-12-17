TARGET = Task1

CC = g++

PREF_OBJ = ./obj/

SRC = $(wildcard *.cpp)

OBJ = $(patsubst %.cpp, $(PREF_OBJ)%.o, $(SRC))

$(TARGET): $(PREF_OBJ) $(OBJ)
	$(CC) $(OBJ) -o $(TARGET)

$(PREF_OBJ)%.o: %.cpp
	$(CC) -c $< -o $@

$(PREF_OBJ):
	mkdir -p $(PREF_OBJ)

clean:
	rm -f $(TARGET) $(PREF_OBJ)*.o