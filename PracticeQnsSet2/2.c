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

void deleteAllOccurence(N**head,N**tail,int k){
    N*x=*head;
    while(x){
        if(x->key==k){
            if(x==*head){
                (*head)=(*head)->next;
                if(*head)((*head)->prev=NULL);
            }
            else{
                if(x->next){
                    x->next->prev=x->prev;
                }
                if(x->prev){
                    x->prev->next=x->next;
                }
            }
        }
        x=x->next;
    }
}

int main(){
    N*head=NULL,*tail=NULL;
    for(int i=0;i<10;i++){
        addN(&head,&tail,8);
    }
        addN(&head,&tail,1);


    deleteAllOccurence(&head,&tail,8);




    N*x=head;
    while(x){
        printf("%d ",x->key);
        x=x->next;
    }
}
