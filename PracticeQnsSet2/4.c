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

int check(N*head){
    N*fast=head,*slow=head;
    while(fast && fast->next){
        slow=slow->next;
        fast=fast->next->next;
    }
    N*curr=slow,*link,*prev=NULL;
    while(curr){
        link=curr->next;curr->next=prev;curr->prev=link;prev=curr;curr=link;
    }
    N*l=head,*r=prev;
    while(r){
        if(l->key!=r->key)return 0;
        l=l->next;r=r->next;
    }
    return 1;
}


int main(){
    N*head=NULL,*tail=NULL;
    addN(&head,&tail,0);
    addN(&head,&tail,1);
    addN(&head,&tail,3);
    addN(&head,&tail,6);
    addN(&head,&tail,9);
    addN(&head,&tail,6);
    addN(&head,&tail,3);
    addN(&head,&tail,1);
    addN(&head,&tail,0);
    // addN(&head,&tail,0);

    int val=check(head);
    if(val)printf("Yes\n");
    else printf("No\n");
}
