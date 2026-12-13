#include "structfunc.h"

struct rabochiy group[10];
int main(void){
    for (int i=0;i<10;i++){
        setter(&group[i]);
        printf("Сотрудник %d\n",i+1);
        view(group[i]);
    }
     return 0;
}