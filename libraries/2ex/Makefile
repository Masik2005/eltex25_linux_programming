CC = gcc
CFLAGS = -Iinclude -fPIC
LDFLAGS = -L. -lapp
TARGET = main
LIB = libapp.so

all: $(LIB) $(TARGET)

%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

$(LIB): walter.o skyler.o heisenberg.o
	$(CC) -shared $^ -o $@

$(TARGET): src/main.c $(LIB)
	$(CC) -Iinclude $< $(LDFLAGS) -o $@
	
run: $(TARGET)
	LD_LIBRARY_PATH=. ./$(TARGET)

clean:
	rm -f *.o $(LIB) $(TARGET)