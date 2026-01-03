#include<stdio.h>
#include<stdlib.h>

void RearrangeHash(int**,int*,int*,int*,int);

void HashInsert(int**arr,int*size,int*k,int val,int*inpOrder,int m){
    int hash1=val%(*k);
    int hash=hash1;
    int i=1;
    while(i<(*k)){
        if((*arr)[hash]!=-1){
            hash=((hash1+(i*i))%(*k));
            if((*arr)[hash]==-1){
                (*arr)[hash]=val;break;
            }
            i++;
        }
        else{
           (*arr)[hash]=val;
            break;
        }
    }
    (*size)++;
    float z=0.75*(*k);
    if((*size)>z){
        RearrangeHash(arr,size,k,inpOrder,m);
    }
}

void RearrangeHash(int**arr,int *size,int *k,int*inpOrder,int m){
    int*newArr=realloc(*arr,2*(*k)*sizeof(int));
    for(int i=0;i<2*(*k);i++)newArr[i]=-1;
    (*k)=2*(*k);
    for(int i=0;i<m;i++){
        int val=inpOrder[i];
        int hash1=val%(*k);
        int hash=hash1;
        int j=1;
        while(j<(*k)){
            if((newArr)[hash]!=-1){
                hash=(hash1+(j*j))%(*k);
                if((newArr)[hash]==-1){
                    (newArr)[hash]=val;break;
                }
                j++;
            }
            else{
                (newArr)[hash]=val;break;
            }
        }
    }
    *arr=newArr;
}
void DisplayTable(int*arr,int k){
    for(int i=0;i<k;i++)printf("%d ",arr[i]);
    printf("\n");
}


int main(){
    int k;scanf("%d",&k);
    int *arr=malloc(k*sizeof(int));
    for(int i=0;i<k;i++)arr[i]=-1;
    int size=0;

    int inpOrder[10000];int m=0;

    getchar();
    while(1){
        char ch;scanf("%c",&ch);
        if(ch=='i'){
            int val;scanf("%d",&val);
            inpOrder[m++]=val;
            HashInsert(&arr,&size,&k,val,inpOrder,m);
            getchar();
        }
        else if(ch=='d'){
            DisplayTable(arr,k);
        }
        else if(ch=='e')break;
    }
}

// 1️⃣ The core issue

// In your code:
// int* newArr = realloc(*arr, 2*(*k)*sizeof(int));
// ...
// *arr = newArr;

// realloc may move the memory to a new location.

// That means the original pointer arr in main() may need to change.

// If the function only took int* arr (i.e., a copy of the pointer), 
// then updating arr = newArr; 
// would only update the local copy — 
// main()’s pointer would remain pointing to the old memory