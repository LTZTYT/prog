#include <stdio.h>
#include "myarrfunc.h"
#define maxarr 50

int main(void){
    int arr[maxarr][maxarr], arrset=0,vrn=0,MaxEl=0,vrn1=0,aa=0,a1=0;
    size_t stroka = 0, stolb = 0;
    int *p = &arr[0][0];
    char ch;
    while(1){
        printf("a - Задать размер массива\n");
        printf("b - Заполнить массив\n");
        printf("c - Представление массива\n");
        printf("d - Определение максимального элемента матрицы\n");
        printf("e - Определение минимального элемента каждого столбца матрицы\n");
        printf("f - Определение количества элементов каждой строки, значения которых выше среднего значения этой строки\n");
        printf("g - Выход\n");
        if(scanf(" %c",&ch)!=1){
            break;
        }
        int c;
        while((c=getchar())!='\n' && c!=EOF);
        switch(ch){
            case 'a':
            case 'A':
                if(scanf("%d %d",&vrn,&vrn1)!=2){
                    while((c=getchar())!='\n' && c!=EOF);
                    break;
                }
                while((c=getchar())!='\n' && c!=EOF);
                if((vrn<=0 || vrn > maxarr) || (vrn1<=0 || vrn1 > maxarr)){
                    break;
                }
                stroka=(size_t)vrn;
                stolb=(size_t)vrn1;

                arrset=1;
                break;
            case 'b':
            case 'B':
                if (arrset != 1) {
                    break;
                }
                int checkeof=0;
                for (size_t i = 0; i < stroka && checkeof==0; i++) {
                size_t normznach = 0;
                while (normznach < stolb) {
                    int peof=scanf("%d", p + i * stolb + normznach);
                    if(peof==EOF){
                        checkeof=1;
                        break;
                    }if(peof!=1){   
                    while ((c = getchar()) != '\n' && c != EOF);
                    printf("Вы ввели неверно строку %zu и столбец %zu\n", i, normznach);
                    } else {
                        normznach++;
                    }
                }
                if(checkeof==0){
                while ((c = getchar()) != '\n' && c != EOF);
                    }
                }
                break;
            case 'c':
            case 'C':
                if(arrset!=1){
                    break;
                }
                for (size_t i = 0; i < stroka; i++){
                    for (size_t j = 0; j < stolb; j++){
                    printf("Значение %d, Адерс %p\n",*(p+i*stolb+j), (void *)(p+i*stolb+j));
                } printf("\n");
            }
                break;
            case 'd':
            case 'D':
            if(arrset!=1){
                    break;
                }
            MaxEl=poloj(p,stroka,stolb);
            if(MaxEl==-1){
                printf("Ошибка\n");
            }else{
                printf("Макс элемент: %d\n",MaxEl);
            }
            break;
            case 'e':
            case 'E':
            if(arrset!=1){
                    break;
                }
            aa=kolelarr(p,stroka,stolb);
            if(aa==-1){
                printf("Ошибка\n");
            }else{
                printf("\n");
            }
            

            break;
            case 'f':
            case 'F':
            if(arrset!=1){
                    break;
                }
            a1=vicelarr(p,stroka,stolb);
            if(a1==-1){
                printf("Ошибка\n");
            }else{
                printf("\n");
            }
            break;
            case 'g':
            case 'G':
                return 0;
            default:
                printf("Неверный выбор\n");
                continue;
        }
    }
}