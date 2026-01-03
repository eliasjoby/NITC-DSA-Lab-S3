#include<stdio.h>
#include<string.h>

struct data{
    int roll;
    char name[50];
    char dept;
};
int main(){
    struct data arr[100];
    int n;scanf("%d",&n);
    for(int i=0;i<n;i++){
        scanf("%d %s %c",&arr[i].roll,arr[i].name,&arr[i].dept);
    }
    getchar();
    printf("Enter name:");char bruh[50];scanf("%s",bruh);
    for(int i=0;i<n;i++){
        if(!strcmp(arr[i].name,bruh)){
            printf("%d %s %c\n",arr[i].roll,arr[i].name,arr[i].dept);
            return 0;
        }
    }
    printf("Not found\n");
}