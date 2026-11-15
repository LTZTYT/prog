#include <stdio.h>
#include "myarrfunc.h"
#define maxarr 100

int main(void){
    int arr[maxarr], arrset=0,vrn=0,lp=0;
    size_t n=0;
    char ch;
    while(1){
        printf("a - Задать размер массива\n");
        printf("b - Заполнить массив\n");
        printf("c - Представление массива\n");
        printf("d - Индекс последнего положительного элемента\n");
        printf("e - Количество элементов между двумя одинаковыми значениями\n");
        printf("f - Количество элементов ниже среднего значения\n");
        printf("g - Выход\n");
        if(scanf(" %c",&ch)!=1){
            break;
        }
        int c;
        while((c=getchar())!='\n' && c!=EOF);
        switch(ch){
            case 'a':
            case 'A':
                if(scanf("%d",&vrn)!=1){
                    while((c=getchar())!='\n' && c!=EOF);
                    break;
                }
                while((c=getchar())!='\n' && c!=EOF);
                if(vrn<=0 || vrn > maxarr){
                    break;
                }
                n=(size_t)vrn;
                arrset=1;
                break;
            case 'b':
            case 'B':
                if(arrset!=1){
                    break;
                }
                for(size_t i=0;i<n;i++){
                if(scanf("%d",arr+i)!=1){
                    i--;
                }
                while((c=getchar())!='\n' && c!=EOF);
                }
                break;
            case 'c':
            case 'C':
                if(arrset!=1){
                    break;
                }
                for(size_t i= 0;i<n;i++){
                    printf("Значение %d, Адерс %p\n",*(arr+i), (void *)(arr+i));
                }
                break;
            case 'd':
            case 'D':
            if(arrset!=1){
                    break;
                }
            if((lp=poloj(arr,n))==-1){
                printf("Нету положительных элементов");
            }else{
                printf("%d\n",lp);
            }
            break;
            case 'e':
            case 'E':
            if(arrset!=1){
                    break;
                }
            if((lp=kolelarr(arr,n))==-1){
                printf("Нету одинаковых");
            }else{
                printf("%d\n",lp);
            }
            break;
            case 'f':
            case 'F':
            if(arrset!=1){
                    break;
                }
            lp=vicelarr(arr,n);
            printf("%d\n",lp);
            break;
            case 'g':
            case 'G':
                return 0;
            default:
                printf("Неверный выбор");
                continue;
        }
    }
}