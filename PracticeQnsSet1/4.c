#include<stdio.h>

void IS(int arr[][1000],int m){
    for(int i=1;i<m;i++){
        int j=i-1,key1=arr[0][i],key2=arr[1][i];
        while(j>=0 && key1<arr[0][j]){
            arr[0][j+1]=arr[0][j];
            arr[1][j+1]=arr[1][j];
            j--;
        }
        arr[0][j+1]=key1;
        arr[1][j+1]=key2;
    }

}

int main(){
    int m,n;
    printf("Enter no.of rows and col: ");scanf("%d %d",&m,&n);
    int data[m][n];
    int arr[2][1000];
    for(int i=0;i<m;i++){
        arr[0][i]=0;arr[1][i]=i;
    }
    printf("Enter the details: ");
    for(int i=0;i<m;i++){
        int sum=0;
        for(int j=0;j<n;j++){
            scanf("%d",&data[i][j]);
            sum+=data[i][j];
        }
        arr[0][i]=sum;
    }
    IS(arr,m);
    printf("The store index is %d and total sales is %d\n",arr[1][m-1],arr[0][m-1]);
}