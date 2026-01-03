#include<stdio.h>
#include<stdlib.h>

typedef struct n{
    int key;
    struct n*prev;
    struct n*next;
}N;

N*createNode(int k){
    N*node=(N*)malloc(sizeof(N));
    node->key=k;
    node->prev=NULL;
    node->next=NULL;
    return node;
}

void addN(N**head,N**tail,int k){
    N*node=createNode(k);
    if(*head==NULL){
        *head=*tail=node;
    }
    else{
        (*tail)->next=node;
        node->prev=(*tail);
        (*tail)=(*tail)->next;
    }
}

void addAfterVal(int k,N**head,N**tail,int val){
    N*node=createNode(k);
    N*x=*head;
    while(x){
        if(x->key==val)break;
        x=x->next;
    }
    if(!x)return;

    if(x==*tail)addN(head,tail,k);
    else{
        N*nextN=x->next;
        x->next=node;
        node->next=nextN;
        nextN->prev=node;
        node->prev=x;
    }
}

int main(){
    N*head=NULL,*tail=NULL;
    for(int i=0;i<10;i++){
        addN(&head,&tail,i+1);
    }
    addAfterVal(100,&head,&tail,6);
    addAfterVal(200,&head,&tail,10);

    N*x=head;
    while(x){
        printf("%d ",x->key);
        x=x->next;
    }
}
