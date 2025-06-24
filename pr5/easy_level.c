#include <stdio.h>
/* Вывести квадратную матрицу по заданному N */
int ex1(){
    int n = 0;
    printf("Введите N \n");
    scanf("%d",&n);
    int count=1;
    int arr[n][n];   
    for (int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            arr[n][n]=count++;
            printf("%d ",arr[n][n]);
        }
        printf("\n");
    }
}
/* Вывести заданный массив размером N в обратном порядке*/
int ex2(){
    int n = 0;
    printf("Введите N \n");
    scanf("%d",&n);
    int arr[n];
    for (int i = 0; i < n; i++){
        arr[i] = i + 1;
    }
    for (int i = n - 1; i >= 0; i--){
        printf("%d ", arr[i]);
    }
    return 0;
}

int ex3(){
    int n = 0;
    printf("Введите N \n");
    scanf("%d",&n);
    int arr[n][n];   
    for (int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            if (i + j < n - 1) {
                arr[i][j] = 0;
            }
            else{ arr[i][j] = 1;
            }
            printf("%d ",arr[i][j]); 
        }
        printf("\n");
    }
    return 0;
}

int ex4(){
        
}

int main(){
    int choice;
    printf("Введите номер задания \n");
    scanf("%d", &choice);
    switch(choice)
    {
        case 1:
            ex1();
        break;

        case 2:
            ex2();

        case 3:
            ex3();
        
        case 4:
            ex4();
        default:
            break;
    }

    return 0;
}