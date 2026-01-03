#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>

void insert1(int*arr,int m,int val,int c1,int c2){
    int hash1=val%m;
    int hash=hash1;
    int i=1;
    while(i<m){
        if(arr[hash]!=-1){
            hash=(hash1+(c1*i)+(c2*i*i))%m;
            if(arr[hash]==-1){
                arr[hash]=val;
                break;
            }
            i++;
        }
        else{
            arr[hash]=val;
                break;
        }
    }
}

int isPrime(int x){
    if(x==2)return 1;
    for(int i=2;i<x;i++){
        if(x%i==0)return 0;
    }
    return 1;
}

void insert2(int *arr,int m,int val){
    //find the double hash function
    
    //largest prime number less than m;
    int r;
    for(int i=m-1;i>=2;i--){
        if(isPrime(i)){
            r=i;break;
        }
    }

    ///blah blah blah
}

int search1(int*arr,int m,int key,int c1,int c2){
    int hash1=key%m;
    int hash=hash1;
    int i=1;
    int idx=-1;
    while(i<m){
        if(arr[hash]!=key){
            hash=(hash1+(c1*i)+(c2*i*i))%m;
            if(arr[hash]==key){
                idx=hash;
                break;
            }
            i++;
        }
        else{
            idx=hash;
            break;
        }
    }
    return idx;
}


void delete1(int *arr,int m,int key,int c1,int c2){
    int idx=search1(arr,m,key,c1,c2);
    arr[idx]=-1;
}


int main(){
    char ch;scanf("%c",&ch);
    int m;scanf("%d",&m);
    int *arr=(int*)malloc(m*sizeof(int));
    for(int i=0;i<m;i++)arr[i]=-1;

    if(ch=='a'){
        //quad probing
        int c1,c2;scanf("%d %d",&c1,&c2);
        getchar();
        while(1){
            char cmd;scanf("%c",&cmd);
            if(cmd=='i'){
                int val;scanf("%d",&val);
            }
            else if(cmd=='s'){
                int key;scanf("%d",&key);
            }
            else if(cmd=='d'){
                int key;scanf("%d",&key);
            }
            else if(cmd=='p'){

            }
            else if(cmd=='t')break;
            getchar();
        }
    }
    else if(ch=='b'){
        // double hashing
    }
}