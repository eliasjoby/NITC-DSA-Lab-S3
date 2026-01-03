#include<stdio.h>
#include<stdlib.h>

typedef struct node{
    int val;
    struct node*next;
}N;

N*createNode(int k){
    N*node=(N*)malloc(sizeof(N));
    if(!node){
        printf("Error\n");
    }
    else{
        node->val=k;node->next=NULL;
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

N*partition(N*head,int bruh){
    if(!head || !(head->next))return head;
    N*dumb1=createNode(-1),*dumb2=createNode(-1);
    N*x=dumb1,*y=dumb2,*z=head;

    while(z){
        if(z->val<bruh){
            x->next=z;
            x=x->next;
        }
        else if(z->val>=bruh){
            y->next=z;
            y=y->next;
        }
        z=z->next;
    }
    y->next=NULL;
    x->next=dumb2->next;
    return dumb1->next;
}

int main(){
    N*head=NULL,*tail=NULL;
    add(&head,&tail,1);
    add(&head,&tail,4);
    add(&head,&tail,3);
    add(&head,&tail,2);
    add(&head,&tail,5);
    add(&head,&tail,2);

    int k=3;
    N*x=partition(head,k);
    while(x){
        printf("%d\t",x->val);
        x=x->next;
    } 
    printf("\n");
}