#include<stdio.h>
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

void newPush(st*s1,int val){
    push(s1,val);
}

int newPop(st*s1,st*s2){
    int val=-1;
    while(!isEmpty(s1)){
        val=pop(s1);
        if(isEmpty(s1)){
            break;
        }
        push(s2,val);
    }
    while(!isEmpty(s2)){
        push(s1,pop(s2));
    }
    return val;
}

int main(){
    int q[1000];
    int tail=-1;
    
    st*s1=(st*)malloc(sizeof(st)),*s2=(st*)malloc(sizeof(st));
    (s1->top)=-1;(s2->top)=-1;

    for(int i=1;i<=10;i++){
        newPush(s1,i);
    }
    for(int i=0;i<8;i++)newPop(s1,s2);

    for(int i=0;i<6;i++){
        printf("%d ",newPop(s1,s2));
    }
    printf("\n");
}