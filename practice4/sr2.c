#include <stdio.h>

int set(int n,int bit){
    printf("Установка: \n");
    n =  n | (1 << (bit - 1));
    for (int i=31;i >= 0;i--){
        printf("%d",(n>>i)&1);
    }
}

int reset(int n,int bit){
    printf("Сброс: \n");
    n =  n & ~(1 << (bit - 1));
    for (int i = 31; i>=0;i--){
        printf("%d",(n>>i)&1);
    }
}

int reverse(int n,int bit){
    printf("Инвертация: \n");
    n = n ^(1 << (bit - 1));
    for (int i=31;i>=0;i--){
        if (i == bit){
            printf("%d",((n>>i)&1)^1);}
        else 
            printf("%d",(n>>i)&1);
    }
}

int main()
{
    printf("\n");
    set(2,1);
    printf("\n");
    reset(3,1);
    printf("\n");
    reverse(2,1);
    return 0;
}