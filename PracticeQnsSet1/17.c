#include<stdio.h>
#include<stdlib.h>

typedef struct s{
    int top;
    int arr[1000];
}st;

void push1(st *s,int key){
    (s->top)++;
    (s->arr)[s->top]=key;
}

int pop1(st *s){
    if((s->top)==-1)return -1;
    int val=(s->arr)[s->top];
    (s->top)--;
    return val;
}

int top1(st *s){
    if((s->top)==-1)return -1;
    return (s->arr)[s->top];
}

int isEmpty1(st *s){
    return (s->top)==-1;
}

void push2(int *q,int *tail,int val){
    (*tail)++;
    q[*tail]=val;
}

int top2(int *q,int *tail){
    if((*tail)==-1)return -1;
    return q[0];
}

int pop2(int *q,int *tail){
    if((*tail)==-1)return -1;
    int val=q[0];
    for(int i=1;i<=*tail;i++)q[i-1]=q[i];
    (*tail)--;
    return val;
}

int isEmpty2(int *tail){
    return (*tail)==-1;
}

int main(){
    int q[1000];
    int tail=-1;
    
    st*s=(st*)malloc(sizeof(st));
    (s->top)=-1;

    int k;scanf("%d",&k);

    for(int i=0;i<=9;i++){
        push2(q,&tail,i+1);
    }



    for(int i=0;i<k;i++){
        push1(s,pop2(q,&tail));
    }
    while(!isEmpty1(s)){
        push2(q,&tail,pop1(s));
    }
    for(int i=0;i<10-k;i++){
        push2(q,&tail,pop2(q,&tail));
    }


    while(!isEmpty2(&tail)){
        printf("%d ",pop2(q,&tail));
    }
    printf("\n");
}