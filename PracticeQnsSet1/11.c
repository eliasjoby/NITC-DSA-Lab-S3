
#include <stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct dat{
    char op[50];
}data;

typedef struct s{
    int top;
    data arr[1000];
}st;

void push(st *s,data key){
    (s->top)++;
    (s->arr)[s->top]=key;
}

data pop(st *s){
    data m;strcpy(m.op,"");
    if((s->top)==-1)return m;
    data val=(s->arr)[s->top];
    (s->top)--;
    return val;
}

data top(st *s){
    data m;strcpy(m.op,"");
    if((s->top)==-1)return m;
    return (s->arr)[s->top];
}

int isEmpty(st *s){
    return (s->top)==-1;
}

int main(){
    st *s=(st*)malloc(sizeof(st));
    (s->top)=-1;

    while(1){
        printf("Press 1 to insert, 2 to Undo, 3 to break: ");int op;scanf("%d",&op);getchar();
        if(op==1){
            data val;
            scanf("%s",val.op);getchar();
            push(s,val);
        }
        else if(op==2){
            data val=pop(s);
            printf("Popped value: %s\n",val.op);
        }
        else break;
    }
}