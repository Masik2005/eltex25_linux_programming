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

int ex4(){
    int found =0;
    char str[50];
    printf("Введи строку ");
    fgets(str,sizeof(str),stdin);
    char ptsr[50];
    printf("Введи подстроку \n");
    fgets(ptsr,sizeof(ptsr),stdin);
    for (int i =0; str[i] != "\0"; i++){
        for( int j = 0; ptsr[j]!= "\0";j++){
            if (str[i+j] != ptsr[j]){
                break;
            }
        }
        if (ptsr[j] =="\0"){
            printf("%d",i);
            found = 1;  
        }
    }
    if (!found){
        printf("Not found");
    }
    
}

int main(){
    int choice;
    printf("Enter a choice \n");
    scanf("%d",&choice);
    switch(choice){
        case 1:
            ex1;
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