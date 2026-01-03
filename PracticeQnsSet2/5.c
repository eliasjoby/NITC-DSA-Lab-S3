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

N*find(N*a,N*b){
    if(!a)return b;
    if(!b)return a;
    
    if(a->key<b->key){
        a->next=find(a->next,b);
        return a;
    }
    else{
        b->next=find(b->next,a);
        return b;
    }
}

N* merge(N*a,N*b){
    N*x=find(a,b);
    N*y=x;
    if(!x)return NULL;
    x->prev=NULL;
    while(x){
        if(x->next){
            x->next->prev=x;
        }
        x=x->next;
    }
    return y;
}


int main(){
    N*head=NULL,*tail=NULL;
    addN(&head,&tail,0);
    addN(&head,&tail,1);
    addN(&head,&tail,2);
    addN(&head,&tail,3);
    addN(&head,&tail,4);
    addN(&head,&tail,5);
    addN(&head,&tail,6);
    addN(&head,&tail,7);
    addN(&head,&tail,8);

    N*head2=NULL,*tail2=NULL;
    addN(&head2,&tail2,20);
    addN(&head2,&tail2,21);
    addN(&head2,&tail2,22);
    addN(&head2,&tail2,23);
    addN(&head2,&tail2,24);
    addN(&head2,&tail2,25);
    addN(&head2,&tail2,26);
    addN(&head2,&tail2,27);
    addN(&head2,&tail2,28);
    addN(&head2,&tail2,29);
    // addN(&head,&tail,0);

    N*x=merge(head,head2);
    while(x && x->next){
        x=x->next;
    }
    N*y=x;
    while(y){
        printf("%d ",y->key);
        y=y->prev;
    }
    printf("\n");
}
