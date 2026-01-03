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
    node->prev=node;
    node->next=node;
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
        node->next=*head;
        (*head)->prev=node;
        (*tail)=(*tail)->next;
    }
}

int countNodes(N*head){
    N*x=head;
    int cnt=0;
    do{
        cnt++;x=x->next;
    }while(x!=head);
    return cnt;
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
    // addN(&head,&tail,9);

    printf("Count: %d\n",countNodes(head));
    
}
