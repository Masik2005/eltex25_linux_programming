#include <stdio.h>
#include <string.h>

void ex1(){

    int num;
    unsigned char new_byte;
    printf("Введите целое положительное число\n");
    scanf("%d",&num);
    printf("Введите новое значение 3 байта\n");
    scanf("%hhu",&new_byte);
    unsigned char *ptr = (unsigned char *)&num;
    ptr[2] = new_byte;
    printf("Новое значение %d", num);

}

void ex2(){
    float x = 5.0;
    printf("x = %f, ", x);

    float y = 6.0;
    printf("y = %f, ", y);

    float *xp = &y;

    float *yp = &y;

    printf("result: %f\n", *xp + *yp);
}

void ex3(){

    int massive[10]={1,2,3,4,5,6,7,8,9,10};
    int *ptr = massive;
    for (int i = 0; i < 10; i++){
        printf("%d ", *ptr);
        ptr++;
    }
}

void ex4(){

    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF); //для чистки буфера

    char str[100];
    char substr[100];
    char *ptr = NULL;
    printf("Введи строку ");
    fgets(str, sizeof(str), stdin);
    str[strcspn(str, "\n")] = '\0';  

    printf("Введи подстроку: ");
    fgets(substr, sizeof(substr), stdin);
    substr[strcspn(substr, "\n")] = '\0';

    for (int i = 0; str[i] != '\0'; i++){
        int j = 0;
        while(substr[j]!='\0' && str[i+j]==substr[j]){
            j++;
        }

        if (substr[j] == '\0'){
            ptr = &str[i];
            break;
        }
    }
    if (ptr != NULL){
        printf("Нашли \n");        
    }
    else{
        printf("Не нашли\n");
    }

}

int main(){
    int choice;
    printf("Enter a choice \n");
    scanf("%d",&choice);
    switch(choice){
        case 1:
            ex1();
        break;

        case 2:
            ex2();
        break;
        
        case 3:
            ex3();
            break;

        case 4:
            ex4();
            break;
        default:
            break;
    }

    return 0;
}