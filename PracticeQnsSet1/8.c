#include<stdio.h>
#include<stdlib.h>

typedef struct N{
    int key;
    struct N*next;
}N;

N*createNode(int val){
    N*node=(N*)malloc(sizeof(N));
    if(!node)printf("Error\n");
    else{
        node->key=val;
        node->next=NULL;
    }
    return node;
}

void add(N**head,N**tail,int val){
    N*node=createNode(val);
    if(*head==NULL){
        *head=*tail=node;
    }
    else{
        (*tail)->next=node;
        (*tail)=node;
    }
}

int main(){
    N*head1=NULL,*tail1=NULL;
    N*head2=NULL,*tail2=NULL;
    
    printf("Enter Numbers n1 and n2: ");int n1,n2;
    scanf("%d %d",&n1,&n2);
    int org1=n1,org2=n2;
    if(n2>n1){
        int temp=n1;n1=n2;n2=temp;
    }
    while(n1>0){
        int rem=n1%10;
        n1/=10;
        add(&head1,&tail1,rem);
    }
    while(n2>0){
        int rem=n2%10;
        n2/=10;
        add(&head2,&tail2,rem);
    }
    N*x=head1,*y=head2;
    int carry=0;
    while(x && y){
        int sum=x->key+y->key+carry;
        int down=sum%10;
        carry=sum/10;
        x->key=down;
        x=x->next;
        y=y->next;
    }
    while(x){
        int sum=x->key+carry;
        int down=sum%10;
        carry=sum/10;
        x->key=down;
        x=x->next;
    }
    if(carry){
        N*node=createNode(carry);
        tail1->next=node;
        tail1=tail1->next;
    }
    
    N*curr=head1,*link,*prev=NULL;
    while(curr){
        link=curr->next;
        curr->next=prev;
        prev=curr;curr=link;
    }
    x=prev;
    while(x){
        printf("%d ",x->key);x=x->next;
    }
    printf("\n");
}