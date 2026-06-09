CC     = gcc
CFLAGS = -Wall -Wextra -std=c99
TARGET = contas

all: $(TARGET)

$(TARGET): contas.c
	$(CC) $(CFLAGS) -o $(TARGET) contas.c

clean:
	rm -f $(TARGET) contas.dat

.PHONY: all clean
