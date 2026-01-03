
#include <stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct s{
    int top;
    int arr[1000];
}st;

void push(st *s,char key){
    (s->top)++;
    (s->arr)[s->top]=key;
}

char pop(st *s){
    if((s->top)==-1)return -1;
    int val=(s->arr)[s->top];
    (s->top)--;
    return val;
}

char top(st *s){
    if((s->top)==-1)return -1;
    return (s->arr)[s->top];
}

int isEmpty(st *s){
    return (s->top)==-1;
}

int check(char *arr){
    st *s=(st*)malloc(sizeof(st));
    (s->top)=-1;

    for(int i=0;i<strlen(arr);i++){
        char ch=arr[i];
        if(ch=='('||ch=='{'||ch=='['){
            push(s,ch);
        }
        else{
            if(isEmpty(s))return 0;
            if((ch==')' && top(s)=='(')||(ch=='}' && top(s)=='{')||(ch==']' && top(s)=='['))pop(s);
            else return 0;
        }
    }
    if(!isEmpty(s))return 0;
    return 1;
}

int main() {
    char inp[50];
    scanf("%s",inp);
    int res=check(inp);
    if(res)printf("Balanced !!\n");
    else printf("Unbalanced\n");
}