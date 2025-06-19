#include <stdio.h>
int set(int n,int bit){
    bit--;
    printf("Установка: \n");
    for (int i=31;i>=0;i--){
        if (i == bit){
            printf("1");}
        else 
            printf("%d",(n>>i)&1);
    }
}

int reset(int n,int bit){
    bit--;
    printf("Сброс: \n");
    for (int i=31;i>=0;i--){
        if (i == bit){
            printf("0");}
        else 
            printf("%d",(n>>i)&1);
    }
}

int reverse(int n,int bit){
    bit--;
    printf("Инвертация: \n");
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