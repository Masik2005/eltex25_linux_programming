CC = gcc
CFLAGS = -Iinclude -fPIC
LDFLAGS = -L. -lapp -ldl
TARGET = main
LIB = libapp.so

all: $(LIB) $(TARGET)

$(LIB): walter.o skyler.o heisenberg.o
	$(CC) -shared $^ -o $@

%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET): src/main.c $(LIB)
	$(CC) $(CFLAGS) $< $(LDFLAGS) -o $@

clean:
	rm -f *.o $(LIB) $(TARGET)

run: main
	./main

.PHONY: all clean