
#include <stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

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

int compute(char *arr){
    st *s=(st*)malloc(sizeof(st));
    s->top=-1;

    int size=strlen(arr);

    for(int i=0;i<size;i++){
        char ch=arr[i];
        if(isdigit(ch)){
            push(s,ch-'0');
        }
        else{
            int t2=pop(s);
            int t1=pop(s);
            int val;
            if(ch=='*')val=t1*t2;
            else if(ch=='-')val=t1-t2;
            else if(ch=='+')val=t1+t2;
            else if(ch=='/')val=t1/t2;

            push(s,val);
        }
    }
    return pop(s);
}

int main(){
    char arr[100];
    printf("Enter the postfix expression to be evaluated: ");
    scanf("%s",arr);getchar();
    printf("The value of the expression is: %d\n",compute(arr));
}