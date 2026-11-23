#include "myarrfunc.h"
#include <stdio.h>
int poloj(const int *p, size_t stroka, size_t stolb){
    if(p==NULL || stroka==0 || stolb==0){
        return -1;
    }
    int el=*p;
    for(size_t i=0; i<stroka;i++){
        for(size_t j=0; j<stolb;j++){
            if (el<*(p+i*stolb+j)){
                el=*(p+i*stolb+j);
            }
        }
    }return el;
}
int kolelarr(const int *p, size_t stroka, size_t stolb){
    if(p==NULL || stroka==0 || stolb==0){
        return -1;
    }
    for(size_t j=0; j<stolb;j++){
        int vel = *(p+0*stolb+j);
        for(size_t i=0; i<stroka;i++){
            int cur = *(p + i * stolb + j);
            if (vel > cur) {
                vel = cur;
        } 
    }printf("%d |",vel); 
}return 0;
}
int vicelarr(const int *p, size_t stroka, size_t stolb){
    if(p==NULL || stroka==0 || stolb==0){
        return -1;
    }
    for (size_t i = 0; i < stroka; i++) {
        long long sum = 0;
        for (size_t j = 0; j < stolb; j++) {
            sum += *(p + i * stolb + j);
        }
        double crznach = (double)sum / (double)stolb;
        int kol = 0;
        for (size_t j = 0; j < stolb; j++) {
            int val = *(p+i*stolb+j);
            if ((double)val > crznach) {
                kol+=1;
            }
        }printf("%d |",kol);
    }
    return 0;
}


