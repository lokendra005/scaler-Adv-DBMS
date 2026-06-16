CC     = gcc
CFLAGS = -Wall -Wextra -std=c11 -pedantic
TARGET = file_io
SRC    = file_io.c

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
