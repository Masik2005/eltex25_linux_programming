#include <stdio.h>
#include "walter.h"    
#include "skyler.h"    
#include "heisenberg.h" 

int main() 
{
    int cartel_power = gustavo(8, 3);  
    printf("Brothers Chicken: %d\n", cartel_power);

    result("Operation completed. ");
    result("Money secured.\n");

    int value = 100;
    int* ptr = &value;
    printf("Before func(): %d\n", value);
    func(ptr);  
    printf("After func(): %d\n", value);

    return 0;
}