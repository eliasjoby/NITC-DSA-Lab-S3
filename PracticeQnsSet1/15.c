
#include <stdio.h>
#include<stdlib.h>

typedef struct s{
    int top;
    int arr[1000];
}st;

void push(st *s,int key){
    (s->top)++;
    (s->arr)[s->top]=key;
}

int pop(st *s){
    if((s->top)==-1)return -1;
    int val=(s->arr)[s->top];
    (s->top)--;
    return val;
}

int top(st *s){
    if((s->top)==-1)return -1;
    return (s->arr)[s->top];
}

int isEmpty(st *s){
    return (s->top)==-1;
}

int main() {
    st *s=(st*)malloc(sizeof(st));
    (s->top)=-1;
    int arr[1000];
    printf("Enter the no.of entries: ");
    int n;
    scanf("%d",&n);
    for(int i=0;i<n;i++)scanf("%d",&arr[i]);
    int pge[n];
    pge[0]=-1;
    push(s,0);
    for(int i=1;i<n;i++){
        while(!(isEmpty(s)) && arr[top(s)]<=arr[i])pop(s);
        if(isEmpty(s))pge[i]=-1;
        else{
            pge[i]=arr[top(s)];
        }
        push(s,i);
    }
    for(int i=0;i<n;i++){
        printf("%d ",pge[i]);
    }
    printf("\n");
}
