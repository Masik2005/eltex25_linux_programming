#include <stdio.h>
/* Вывести квадратную матрицу по заданному N */
void ex1() {
    int n = 0;
    printf("Введите N \n");
    scanf("%d", &n);
    int count = 1;
    int arr[n][n];
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            arr[i][j] = count++;
            printf("%d ", arr[i][j]);
        }
        printf("\n");
    }
}

/* Вывести заданный массив размером N в обратном порядке*/
void ex2(){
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
}

/* Заполнить верхний треугольник матрицы 0, а нижний 1.*/
void ex3(){
    int n = 0;
    printf("Введите N \n");
    scanf("%d",&n);
    int arr[n][n];   
    for (int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            if (i + j < n - 1) {
                arr[i][j] = 0;
            }
            else { 
                arr[i][j] = 1;
            }
            printf("%d ",arr[i][j]); 
        }
        printf("\n");
    }
}

/*Заполнить матрицу числами от 1 до N2 улиткой.*/
void ex4() {
    int n = 0;
    printf("Введите N \n");
    scanf("%d", &n);
    int verh = 0, niz = n - 1;
    int levo = 0, pravo = n - 1;
    int count = 1;
    int arr[n][n];
    // Заполняем нулями
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            arr[i][j] = 0;
        }
    }
    while (verh <= niz && levo <= pravo) {
        // Слева направо
        for (int i = levo; i <= pravo; i++) {
            arr[verh][i] = count++;
        }
        verh++;
        // Сверху вниз
        for (int i = verh; i <= niz; i++) {
            arr[i][pravo] = count++;
        }
        pravo--;
        // Справа налево
        if (verh <= niz) {
            for (int i = pravo; i >= levo; i--) {
                arr[niz][i] = count++;
            }
            niz--;
        }
        // Снизу вверх
        if (levo <= pravo) {
            for (int i = niz; i >= verh; i--) {
                arr[i][levo] = count++;
            }
            levo++;
        }
    }
    printf("Beautiful matrix ╥﹏╥\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%4d ", arr[i][j]);
        }
        printf("\n");
    }
}

/*. Поменять в целом положительном числе (типа int) значение третьего
байта на введенное пользователем число (изначальное число также
вводится с клавиатуры) через указатель (не применяя битовые
операции).*/

int ex5(){
    printf("Введите целое положительное число\n");
    int n = 287454020;
    printf("Поменяйте 3 байт");
    unsigned char *byte;
    scanf("%hhu",&byte);
    unsigned char* ptr = &n;
    ptr[2]=byte;
    printf("New number: %x\n", n);

    return 0;

}

int main(){
    int choice;
    printf("Введите номер задания \n");
    printf("1. Вывести квадратную матрицу по заданному N.\n");
    printf("2. Вывести заданный массив размером N в обратном порядке.\n");
    printf("3. Заполнить верхний треугольник матрицы 0, а нижний 1.\n");
    printf("4. Заполнить матрицу числами от 1 до N^2 улиткой.\n");
    scanf("%d", &choice);
    switch(choice)
    {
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

        case 5:
            ex5();
            break;

        default:
            break;
    }

    return 0;
}