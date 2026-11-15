#include "myarrfunc.h"
int poloj(const int *arr,size_t n){
    if(arr==NULL || n==0){
        return -1;
    }
    int el=-1;
    for(size_t i=0;i<n;i++){
        if(*(arr+i)>0){
            el=i;
        }
    }
    return el;
}
int kolelarr(const int *arr,size_t n){
    if(arr==NULL || n<2){
        return -1;
    }
    int i1=-1,j1=-1;
    for(size_t i=0;i<n;i++){
        for(size_t j=i+1;j<n;j++){
            if(*(arr+i)==*(arr+j)){
                i1=i;
                j1=j;
                return j1-i1-1;
            }
        }
    }
    return -1;
}
int vicelarr(const int *arr,size_t n){
    if(arr==NULL || n==0){
        return -1;
    }
    long long int sum=0;
    for(size_t i=0;i<n;i++){
        sum+=*(arr+i);
    }
    double crznach=(double)sum/n;
    int k=0;
    for(size_t i=0;i<n;i++){
        if(*(arr+i)<crznach){
            k+=1;
        }
    }
    return k;
}


