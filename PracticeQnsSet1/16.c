#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include<math.h>
#include<limits.h>

typedef struct ticket{
    int tok;
    char name[50];
}T;

void push2(T *q,int *tail,T val){
    (*tail)++;
    q[*tail]=val;
}

T top2(T *q,int *tail){
    T m;
    m.tok=-1;strcpy(m.name,"");
    if((*tail)==-1)return m;
    return q[0];
}

T pop2(T *q,int *tail){
    T m;
    m.tok=-1;strcpy(m.name,"");
    if((*tail)==-1)return m;
    T val=q[0];
    for(int i=1;i<=*tail;i++)q[i-1]=q[i];
    (*tail)--;
    return val;
}

int isEmpty2(int *tail){
    return (*tail)==-1;
}

int main(){
    T q[1000];
    int tail=-1;

    int token=0;

    while(1){
        printf("Enter 1 to push, 2 to pop, 3 to display current order,4 to terminate the program\n");
        int op;scanf("%d",&op);getchar();
        if(op==1){
            token++;
            T val;
            scanf("%s",val.name);getchar();val.tok=token;
            push2(q,&tail,val);
        }
        else if(op==2){
            T val=pop2(q,&tail);
            printf("Token no: %d\tName: %s\n",val.tok,val.name);
        }
        else if(op==3){
            T q2[1000];
            int tail2=-1;
            printf("Current State of the Queue :-\n");
            while(!isEmpty2(&tail)){
                T val=pop2(q,&tail);
                push2(q2,&tail2,val);
                printf("%d %s\t",val.tok,val.name);
            }
            while(!isEmpty2(&tail2)){
                push2(q,&tail,pop2(q2,&tail2));
            }
        }
        else break;
    }

}