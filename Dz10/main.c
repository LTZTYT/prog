/* ENCODING: UTF-8 */

#include <stdio.h>
#include "stringfunc.h"

int main(int argc, char *argv[])
{
    if (argc < 2) {
        return 2;
    }
    if (argc > 2) {
        fprintf(stderr, "Ошибка\n");
        return 2;
    }
    if (my_strcmp(argv[1], "1") == 0) {
        return task1();
    }

    if (my_strcmp(argv[1], "2") == 0) {
        return task2();
    }
    if (my_strcmp(argv[1], "3") == 0) {
        return task3();
    }
    if (my_strcmp(argv[1], "4") == 0) {
        return task4();
    }
    fprintf(stderr, "Ошибка\n");
    return 4;
}