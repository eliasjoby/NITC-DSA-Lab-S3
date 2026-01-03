#include<stdio.h>
#include<stdlib.h>


typedef struct s{
    int top;
    int arr[1000];
}st;

void push(st *s,int key){
    (s->top)++;
    (s->arr)[s->top]=key;
}

int pop(st *s){
    if((s->top)==-1)return -1;
    int val=(s->arr)[s->top];
    (s->top)--;
    return val;
}

int top(st *s){
    if((s->top)==-1)return -1;
    return (s->arr)[s->top];
}

int isEmpty(st *s){
    return (s->top)==-1;
}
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

int palindromicSubListExistence(N*head){
    int n=countNodes(head);
    N*start=head;
    N*x=head;
    for(int i=0;i<n;i++){
        st *s=(st*)malloc(sizeof(st));
        s->top=-1;
        int cnt=n;
        int maxiSize=0;
        int c=0;
        while(cnt--){
            int val=x->key;
            if(isEmpty(s) || top(s)!=val){
                push(s,val);
                c=0;
            }
            else if(top(s)==val){
                c+=2;pop(s);
                if(c>maxiSize)maxiSize=c;
            }
            x=x->next;
        }
        if(maxiSize>=3)return 1;
        while(!isEmpty(s))pop(s);
        x=start->next;
    }
    return 0;
}

int main(){
    N*head=NULL,*tail=NULL;

    addN(&head,&tail,9);
    addN(&head,&tail,6);
    addN(&head,&tail,7);
    addN(&head,&tail,9);
    addN(&head,&tail,8);
    // addN(&head,&tail,4);
    addN(&head,&tail,3);
    addN(&head,&tail,7);
    addN(&head,&tail,8);
    // addN(&head,&tail,9);
    int res=palindromicSubListExistence(head);
    if(res)printf("Yes\n");
    else printf("No\n");
}