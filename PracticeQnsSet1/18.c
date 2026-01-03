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

void pab(st *s,int val){
    if(isEmpty1(s)){
        push1(s,val);
        return;
    }
    int num=pop1(s);
    pab(s,val);
    push1(s,num);
}

void revSt(st *s){
    if(isEmpty1(s))return;
    int num=pop1(s);
    revSt(s););
    pab(s,num);
}

int main(){
    int q[1000];
    int tail=-1;
    
    st*s=(st*)malloc(sizeof(st));
    (s->top)=-1;
    
    int n;scanf("%d",&n);
    int entry[1000];
    for(int i=0;i<n;i++)scanf("%d",&entry[i]);
    for(int i=n/2;i<n;i++)push2(q,&tail,entry[i]);
    for(int i=0;i<n/2;i++)push1(s,entry[i]);
    
    revSt(s);
    
    for(int i=0;i<n/2;i++){
        push2(q,&tail,pop1(s));
        int num=pop2(q,&tail);
        push2(q,&tail,num);
    }
    int ans[n];
    int j=0;
    while(!isEmpty2(&tail)){
        ans[j++]=pop2(q,&tail);
    }
    
    for(int i=0;i<n;i++)printf("%d ",ans[i]);
    printf("\n");
}


// typedef struct Node{
//     int key;
//     struct Node*next;
// }N;

// N*createNode(int val){
//     N*node=(N*)malloc(sizeof(N));
//     if(node==NULL)printf("Error\n");
//     else{
//         node->key=val;
//         node->next=NULL;
//     }
//     return node;
// }


















