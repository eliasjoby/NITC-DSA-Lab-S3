#include<stdio.h>
#include<stdlib.h>
#include<limits.h>

int mini(int a,int b){
    if(a<b)return a;
    return b;
}

void FW(int **arr,int n){
    for(int k=0;k<n;k++){
        for(int i=0;i<n;i++){
            for(int j=0;j<n;j++){
                arr[i][j]=mini(arr[i][j],arr[i][k]+arr[k][j]);
            }
        }
    }
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            if(arr[i][j]==10000)arr[i][j]=-1;
        }
    }
}

int main(){
    int n;scanf("%d",&n);

    int**arr=(int**)malloc(n*sizeof(int*));
    for(int i=0;i<n;i++){
        arr[i]=(int*)malloc(n*sizeof(int));
    }

    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            int num;scanf("%d",&num);
            arr[i][j]=num;
        }
    }

    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            if(arr[i][j]==-1)arr[i][j]=10000;
        }
    }

    FW(arr,n);

    printf("\n");
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            printf("%d ",arr[i][j]);
        }
        printf("\n");
    }
}