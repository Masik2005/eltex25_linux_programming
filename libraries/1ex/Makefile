all: main

libapp.a: src/walter.o src/skyler.o src/heisenberg.o
	ar rcs libapp.a src/*.o

src/%.o: src/%.c
	gcc -Iinclude -c $< -o $@

main: src/main.c libapp.a
	gcc -Iinclude src/main.c -L. -lapp -o main

run: main
	./main

clean:
	rm -f src/*.o libapp.a main

.PHONY: all run clean