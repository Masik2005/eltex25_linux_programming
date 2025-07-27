#include <heisenberg.h>
#include <stdio.h>

int func(int* a) {
    *a += 50;  
    return *a;
}