#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include<math.h>
#include<limits.h>

void push(int *q,int *tail,int val){
    (*tail)++;
    q[*tail]=val;
}

int top(int *q,int *tail){
    if((*tail)==-1)return -1;
    return q[0];
}

int pop(int *q,int *tail){
    if((*tail)==-1)return -1;
    int val=q[0];
    for(int i=1;i<=*tail;i++)q[i-1]=q[i];
    (*tail)--;
    return val;
}

int isEmpty(int *tail){
    return (*tail)==-1;
}

int main(){
    int q[1000];
    int tail=-1;

    printf("Enter the number to converted into binary format: ");
    int n;scanf("%d",&n);

    int org=n;
    int ans=0;int i=0;
    while(n>0){
        int rem=n%2;
        n/=2;
        int tensexpo=1;
        for(int j=0;j<i;j++){
            tensexpo*=10;
        }
        ans+=(rem*tensexpo);
        i++;
    }
    printf("The binary representation of %d is %d\n",n, ans);
}
