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
    int k;scanf("%d",&k);
    N*head=NULL,*tail=NULL;
    add(&head,&tail,0);
    add(&head,&tail,1);
    add(&head,&tail,2);
    add(&head,&tail,3);
    add(&head,&tail,4);
    add(&head,&tail,5);
    add(&head,&tail,6);
    add(&head,&tail,7);
    add(&head,&tail,8);
    add(&head,&tail,9);



    N*x=head;
    N*start_Prev=NULL;
    N*newH;
    int flag=0;
    while(x){
        N*y=x;
        int cnt=k;
        while(y && cnt>0){
            if(!flag){
                newH=y;
            }
            y=y->next;cnt--;
        }
        if(cnt){
            if(start_Prev)start_Prev->next=x;
            break;
        }
        flag=1;
        N*link,*prev=NULL,*curr=x;
        while(curr!=y){
            link=curr->next;curr->next=prev;prev=curr;curr=link;
        }
        if(start_Prev){
            start_Prev->next=prev;
        }
        start_Prev=x;
        x=curr;
    }
    x=newH;
    while(x){
        printf("%d ",x->key);
        x=x->next;
    }
    printf("\n");

    /*
    //recursive version

    rev(N*head,int k){
        if(!head || !head->next)return head;

        N*x=head;
        for(int i=0;i<k;i++){
            if(!x)return head;
            x=x->next;
        }
        
        int cnt=k;
        N*curr=head,*link,*prev=NULL;
        while(cnt--){
            link=curr->next;curr->next=prev;prev=curr;curr=link;
        }
        head->next=rev(curr,k);
        return prev;
    }

    */
}