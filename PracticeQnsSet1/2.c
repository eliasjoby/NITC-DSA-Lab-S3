#include<stdio.h>

int main(){
    int arr[4];
    for(int i=0;i<4;i++)arr[i]=0;
    char inp[1000];
    int n;scanf("%d",&n);getchar;
    for(int i=0;i<n;i++){
        scanf("%c",&inp[i]);getchar();
        arr[inp[i]-'A']++;
    }
    int maxiVal=0;char maxiChar='A';
    for(int i=0;i<4;i++){
        if(arr[i]>maxiVal){
            maxiVal=arr[i];
            maxiChar=i+'A';
        }
    }
    printf("The most frequent choice in the MCQ test is: %c\n",maxiChar);
}