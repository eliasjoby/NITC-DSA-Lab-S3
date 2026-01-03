#include<stdio.h>
#include<stdlib.h>

typedef struct node{
    int key;
    struct node*next;
}N;

N*createNode(int val){
    N*node=(N*)malloc(sizeof(N));
    if(!node)printf("Error !!\n");
    else{
        node->key=val;
        node->next=NULL;
    }
    return node;
}

void add(N**head,N**tail,int val){
    N*node=createNode(val);
    if(*head==NULL){
        *head=*tail=node;return;
    }
    else{
        (*tail)->next=node;
        (*tail)=(*tail)->next;
    }
}

int check(N*head){
    N*slow=head,*fast=head;
    while(fast && fast->next){
        slow=slow->next;fast=fast->next->next;
    }
    N*curr=slow,*prev=NULL,*link;
    while(curr){
        link=curr->next;
        curr->next=prev;
        prev=curr;
        curr=link;
    }
    N*r=prev;
    N*l=head;
    while(r){
        if(l->key!=r->key)return 0;
        l=l->next;r=r->next;
    }
    return 1;
}

int main(){
    N*head=NULL,*tail=NULL;
    add(&head,&tail,0);
    add(&head,&tail,1);
    add(&head,&tail,2);
    add(&head,&tail,3);
    add(&head,&tail,4);
    // add(&head,&tail,4);
    add(&head,&tail,3);
    add(&head,&tail,2);
    add(&head,&tail,1);
    add(&head,&tail,0);

    int res=check(head);
    if(res)printf("Palindrome!!\n");
    else printf("Not a palindrome\n");
}