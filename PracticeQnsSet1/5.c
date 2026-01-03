#include<stdio.h>
#include<string.h>

struct data{
    int size;
    char name[50];
};

int main(){
    int n;scanf("%d",&n);getchar();
    struct data arr[n];
    for(int i=0;i<n;i++){
        char bruh[50];
        int j=0;char c;
        while(j<50 && (c=getchar())!='\n'){
            bruh[j++]=c;
        }
        bruh[j]='\0';
        arr[i].size=j;
        strcpy(arr[i].name,bruh);
    }

    //IS
    for(int i=1;i<n;i++){
        int j=i-1;
        struct data temp=arr[i];
        char key[50];strcpy(key,temp.name);
        while(j>=0 && strlen(key)<strlen(arr[j].name)){
            arr[j+1]=arr[j];
            j--;
        }
        arr[j+1]=temp;
    }
    
    for(int i=0;i<n;i++){
        printf("%s\n",arr[i].name);
    }
}