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

N* rev(N**head,N**tail){
    N*curr=*head,*link,*prev=NULL;
    while(curr){
        link=curr->next;
        curr->next=prev;
        curr->prev=link;
        prev=curr;
        curr=link;
    }
    return prev;
}

int main(){
    N*head=NULL,*tail=NULL;
    for(int i=0;i<10;i++){
        addN(&head,&tail,i+1);
    }
    head=rev(&head,&tail);
    N*x=head;
    while(x){
        printf("%d ",x->key);
        x=x->next;
    }
}
