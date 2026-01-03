#include<stdio.h>
#include<stdlib.h>

typedef struct n{
    int key;
    struct n*prev;
    struct n*next;
}N;

typedef struct info{
    struct n* head1;
    struct n*tail1;
    struct n*head2;
    struct n*tail2;
}Info;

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

Info split(N**head,N**tail){
    N*slow=*head,*fast=*head;
    do{
        slow=slow->next;
        fast=fast->next->next;
    }while(fast && fast->next!=*head && fast!=*head);
    N*head1=*head,*head2=slow;
    N*x=head1;
    while(x && x->next!=head2)x=x->next;
    N*tail1=x;
    x->next=NULL;
    head1->prev=NULL;

    x=head2;
    while(x && x->next!=head1)x=x->next;
    N*tail2=x;
    x->next=NULL;
    head2->prev=NULL;

    Info bruh;
    bruh.head1=head1;bruh.tail1=tail1;bruh.head2=head2;bruh.tail2=tail2;
    return bruh;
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
    addN(&head,&tail,9);
    addN(&head,&tail,10);
    addN(&head,&tail,11);

    Info dude=split(&head,&tail);
    N*head1=dude.head1;
    while(head1){
        printf("%d ",head1->key);
        head1=head1->next;
    }
    printf("\n");

    N*head2=dude.head2;
    while(head2){
        printf("%d ",head2->key);
        head2=head2->next;
    }
    printf("\n");
}
