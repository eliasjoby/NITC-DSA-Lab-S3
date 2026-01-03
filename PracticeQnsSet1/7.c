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

int main(){
    int m,n;scanf("%d %d",&m,&n);
    N*head=NULL,*tail=NULL;
    // add(&head,&tail,0);
    add(&head,&tail,1);
    add(&head,&tail,2);
    add(&head,&tail,3);
    add(&head,&tail,4);
    add(&head,&tail,5);
    // add(&head,&tail,6);
    // add(&head,&tail,7);
    // add(&head,&tail,8);
    // add(&head,&tail,9);

    N*y=head;
    for(int i=1;i<n;i++)y=y->next;
    N*nextH=y->next;
    N*x=head;
    N*prevTail;
    if(m!=1){
        for(int i=1;i<m;i++){
            prevTail=x;
            x=x->next;
        }
    }
    N*curr=x,*link,*prev=NULL;
    while(curr!=nextH){
        link=curr->next;curr->next=prev;prev=curr;curr=link;
    }
    N*ans;
    if(m==1){
        head->next=nextH;
        head=prev;
    }
    else{
        prevTail->next=prev;
        x->next=nextH;
    }

    x=head;
    while(x){
        printf("%d ",x->key);
        x=x->next;
    }
    printf("\n");
}