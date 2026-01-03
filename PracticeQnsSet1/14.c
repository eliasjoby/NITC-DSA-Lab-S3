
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

int main(){
    st*s1=(st*)malloc(sizeof(st)),*s2=(st*)malloc(sizeof(st));
    (s1->top)=-1;(s2->top)=-1;

    printf("Enter the n: ");int n;scanf("%d",&n);
    for(int i=0;i<n;i++){
        int val;scanf("%d",&val);
        push(s1,val);
    }
    
    while(!isEmpty(s1)){
        push(s2,pop(s1));
    }
    while(!isEmpty(s2)){
        if(isEmpty(s1)){
            push(s1,pop(s2));continue;
        }
        while(!isEmpty(s2) && top(s1)>top(s2)){
            push(s1,pop(s2));
        }
        if(top(s1)<top(s2)){
            int val=pop(s2);
            while(!isEmpty(s1) && top(s1)<val){
                push(s2,pop(s1));
            }
            push(s1,val);
            while(!isEmpty(s2) && top(s2)<top(s1)){
                push(s1,pop(s2));
            }
        }
    }

    printf("The sorted elements are: ");
    while(!isEmpty(s1)){
        printf("%d ",pop(s1));
    }
    printf("\n");
}