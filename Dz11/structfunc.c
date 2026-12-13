#include "structfunc.h"

void setter(struct rabochiy *person){
    scanf("%30s",person->name);
    scanf("%30s",person->chin);
    scanf("%f",&person->value);
    scanf("%f",&person->ctaj);
}

void view(const struct rabochiy person){
    printf("Имя: %s\n",person.name);
    printf("Должность: %s\n",person.chin);
    printf("Зарплата: %.2f\n",person.value);
    printf("Стаж: %.1f\n",person.ctaj);
}