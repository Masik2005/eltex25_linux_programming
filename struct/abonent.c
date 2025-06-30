#include <stdio.h>

#define abonents 100

struct abonent{
    char name[10];
    char second_name[10];
    char tel[10];
};

void print_all_abonents(struct abonent list[], abonents) {
    int found = 0;  
    printf("\nСписок абонентов:\n");
    for (int i = 0; i < abonents; i++) {
        if (list[i].name[0] != '\0') {  
            printf("%d. %s %s, Телефон: %s\n",
                   i + 1,
                   list[i].name,
                   list[i].second_name,
                   list[i].tel);
            found = 1;
        }
    }
    if (!found) {
        printf("Справочник пуст.\n");
    }
}

void print_menu() {
    printf("\n--- Абонентский справочник ---\n");
    printf("1) Добавить абонента\n");
    printf("2) Удалить абонента\n");
    printf("3) Поиск абонентов по имени\n");
    printf("4) Вывод всех записей\n");
    printf("5) Выход\n");
    printf("Выберите пункт меню: ");
}

int main(void){
    struct abonent list[abonents];
    int i, n, choice;

    printf("Выберите пункт");
    void print_menu();
    scanf("%d",&choice);
    switch(choice){
        case 1:

            break;
        case 2:

            break;

        case 3:

        default:
            break;
    }
}