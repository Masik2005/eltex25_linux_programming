#include <stdio.h>
#include <string.h>

#define abonents 100

struct abonent{
    char name[10];
    char second_name[10];
    char tel[10];
};

void print_all_abonents(struct abonent list[], int size) {
    int found = 0;
    printf("\nСписок абонентов:\n");
    for (int i = 0; i < size; i++) {
        if (list[i].name[0] != '\0') { 
            printf("%d. %s %s, Телефон: %s\n", i + 1,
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

int print_menu() {
    printf("\n--- Абонентский справочник ---\n");
    printf("1) Добавить абонента\n");
    printf("2) Удалить абонента\n");
    printf("3) Поиск абонентов по имени\n");
    printf("4) Вывод всех записей\n");
    printf("5) Выход\n");
    printf("Выберите пункт меню: \n");
    return 0;
}

void dobavlenie(struct abonent list[],int size){
    int i;
    for (i = 0; i < size;i++){
        if (list[i].name[0] == '\0'){
            printf("Введи имя\n");
            scanf("%10s",list[i].name);
            printf("Введи фамилию\n");
            scanf("%10s",list[i].second_name);
            printf("Введи номер\n");
            scanf("%10s",list[i].tel);
            printf("Spasibo");
            return;
        }
    }
    printf("нет места\n");
}
void udalenie(struct abonent list[], int size){
    int num;
    printf("Введите номер абонента для удаления: \n");
    scanf("%d", &num);

    if (num < 1 || num > size) {
        printf("Некорректный номер!\n");
        return;
    }

    if (list[num - 1].name[0] == '\0') {
        printf("Абонент отсутствует.\n");
        return;
    }

    list[num - 1].name[0] = '\0';
    list[num - 1].second_name[0] = '\0';
    list[num - 1].tel[0] = '\0';

    printf("Абонент удалён.\n");
}
void search(struct abonent list[], int size){
    char name[10];
    printf("Введите имя для поиска \n");
    scanf("%9s",name);
    int found = 0;
    for (int i = 0;i < size; i++){
        if (strcmp(list[i].name, name) == 0){
            found = 1;
            printf("%s %s, %s",
                   list[i].name,
                   list[i].second_name,
                   list[i].tel);
        }

    }
    if (!found){
        printf("Sorry не нашли \n");
    }
}
int handle_choice(int choice, struct abonent list[]){
            switch(choice){
                case 1:
                    dobavlenie(list,abonents);
                    break;
                case 2:
                    udalenie(list, abonents);
                    break;
                case 3:
                    search(list, abonents);
                    break;
                case 4:
                    print_all_abonents(list, abonents);
                    break;
                case 5:
                    return 0;
                default:
                    printf("Poputal bratka");
        }
}
int main(void){
    struct abonent list[abonents];
    int i, n, choice;
    for (int i = 0; i < abonents; i++) {
        list[i].name[0] = '\0';
    }
    strcpy(list[0].name, "Bubuka");
    strcpy(list[0].second_name, "Groot");
    strcpy(list[0].tel, " 12345678");
    strcpy(list[1].name, "Gemoss");
    strcpy(list[1].second_name, "Sobol");
    strcpy(list[1].tel, "123321");
    do {
        printf("\nВыберите пункт \n");
        print_menu();
        scanf("%d",&choice);
        handle_choice(choice,list);
   } while (choice != 5);
}