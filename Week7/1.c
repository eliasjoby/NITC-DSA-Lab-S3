#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>

typedef struct node{
    int key;
    int id;
    
    int deg;
    struct node*par;
    struct node*child;
    struct node*sib;
}N;

N*createNode(int id,int key){
    N*node=(N*)malloc(sizeof(N));
    node->key=key;node->id=id;node->deg=0;
    node->par=NULL;node->child=NULL;node->sib=NULL;
    return node;
}

N*mergeTrees(N*t1,N*t2){
    if(t2->key>t1->key){
        N*temp=t1;t1=t2;t2=temp;
    }

    t1->par=t2;
    t1->sib=t2->child;
    t2->child=t1;
    (t2->deg)++;
    return t2;
}


//single list of Bino.Trees sorted by degrees
N*mergeHeaps(N*h1,N*h2){
    if(!h1)return h2;
    if(!h2)return h1;

    N*head=NULL;
    N*tail=NULL;

    N*x=h1,*y=h2;

    if(x->deg<=y->deg){
        head=x;x=x->sib;
    }
    else{
        head=y;y=y->sib;
    }
    tail=head;

    while(x && y){
        if(x->deg<=y->deg){
            tail->sib=x;
            x=x->sib;
        }
        else{
            tail->sib=y;
            y=y->sib;
        }
        tail=tail->sib;
    }
    if(x){
        tail->sib=x;
    }
    else{
        tail->sib=y;
    }
    return head;
}

N*unionHeaps(N*h1,N*h2){
    N*h=mergeHeaps(h1,h2);

    if(!h)return NULL;

    N*prev=NULL;N*curr=h;N*link=curr->sib;

    while(link){
        if(curr->deg!=link->deg || (link->sib && link->sib->deg==curr->deg)){
            prev=curr;
            curr=link;
        }
        else{
            if(curr->key<=link->key){
                curr->sib=link->sib;
                curr=mergeTrees(curr,link);
            }
            else{
                if(prev){
                    prev->sib=link;
                }
                else{
                    h=link;
                }
                curr=mergeTrees(link,curr);
            }
        }
        link=curr->sib;
    }
    return h;
}

N*insert(N*h,int id,int key){
    N*node=createNode(id,key);
    return unionHeaps(h,node);
}

N*findMin(N*h){
    if(!h)return NULL;
    N*mini=h;
    N*x=h->sib;
    while(x){
        if(x->key<mini->key){
            mini=x;
        }
        x=x->sib;
    }
    return mini;
}

N*revList(N*h){
    N*prev=NULL;N*curr=h;N*link;
    while(curr){
        link=curr->sib;
        curr->sib=prev;
        curr->par=NULL;//
        prev=curr;
        curr=link;
    }
    return prev;
}

N*extractMin(N**h){
    if(!(*h))return NULL;

    N*mini=*h;
    N*miniPrev=NULL;

    N*curr=*h;N*prev=NULL;

    while(curr->sib){
        if(curr->sib->key<mini->key){
            mini=curr->sib;
            miniPrev=curr;
        }
        prev=curr;
        curr=curr->sib;
    }

    if(miniPrev)miniPrev->sib=mini->sib;
    else{
        *h=mini->sib;
    }

    N*childList=revList(mini->child);
    *h=unionHeaps(*h,childList);

    return mini;
}

int search(N*h,int tgtid){
    if(!h)return 0;
    if(h->id==tgtid)return 1;

    if(search(h->child,tgtid))return 1;
    return search(h->sib,tgtid);
}

N*findNode(N*h,int tgtid){
    if(!h)return NULL;
    if(h->id==tgtid)return h;

    N*res=findNode(h->child,tgtid);
    if(res)return res;
    return findNode(h->sib,tgtid);
}

void bubbleUp(N**h,N*node,int newKey){
    node->key=newKey;
    N*x=node;
    while(x->par && x->key<x->par->key){
        //swap
        int temp=x->id;x->id=x->par->id;x->par->id=temp;
        temp=x->key;x->key=x->par->key;x->par->key=temp;

        x=x->par;
    }
}

void decKey(N**h,int id, int newKey){
    N*node=findNode(*h,id);
    if(!node){
        printf("FALSE\n");return;
    }
    bubbleUp(h,node,newKey);
}

void LOT(N*x){
    if(!x)return;

    N*q[10000];
    int f=0,r=0;
    q[r++]=x;

    while(f<r){
        N*curr=q[f++];
        printf("%d ",curr->id);

        N*child=curr->child;
        while(child){
            q[r++]=child;
            child=child->sib;
        }
    }
}

void display(N*h){
    N*x=h;
    while(x){
        LOT(x);
        x=x->sib;
    }
    printf("\n");
}

int main(){
    N*h=NULL;
    while(1){
        char cmd;scanf("%c",&cmd);
        if(cmd=='i'){
            int id,key;scanf("%d %d",&id,&key);
            h=insert(h,id,key);
        }
        else if(cmd=='p'){
            display(h);
        }
        else if(cmd=='s'){
            int id;
            scanf("%d",&id);
            if(search(h,id)){
                printf("TRUE\n");
            }
            else printf("FALSE\n");
        }
        else if(cmd=='d'){
            int id,newKey;scanf("%d %d",&id,&newKey);
            if(!search(h,id)){
                printf("FALSE\n");
                continue;
            }
            decKey(&h,id,newKey);
        }
        else if(cmd=='e'){
            if(!h){
                printf("FALSE\n");
                continue;
            }
            N*node=extractMin(&h);
            printf("%d\n",node->id);
        }
        else if(cmd=='x')break;
        getchar();
    }
}