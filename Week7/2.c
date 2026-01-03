#include<stdio.h>
#include<stdlib.h>

typedef struct node{
    int key;
    int ht;
    struct node*l;
    struct node*r;
}N;

typedef struct bst{
    struct node*root;
}bst;

N*createNode(int key){
    N*node=(N*)malloc(sizeof(N));
    node->key=key;
    node->ht=0;
    node->l=NULL;node->r=NULL;
    return node;
}

int height(N*x){
    if(!x)return -1;
    return x->ht;
}

int maxi(int a,int b){
    return (a>b)? a:b;
}

int getBal(N*x){
    if(!x)return 0;

    return (height(x->r)-height(x->l));
}

N*rightRot(N*x){
    N*y=x->l;
    N*t2=y->r;
    y->r=x;
    x->l=t2;

    x->ht=maxi(height(x->l),height(x->r))+1;
    y->ht=maxi(height(y->l),height(y->r))+1;

    return y;
}

N*leftRot(N*x){
    N*y=x->r;
    N*t2=y->l;
    
    y->l=x;
    x->r=t2;

    x->ht=maxi(height(x->l),height(x->r))+1;
    y->ht=maxi(height(y->l),height(y->r))+1;

    return y;
}

N*insert(N*x,int key){
    if(!x){
        N*y=createNode(key);
        return y;
    }
    else if(x->key<key){
        x->r=insert(x->r,key);
    }
    else if(x->key>key){
        x->l=insert(x->l,key);
    }
    else{
        return x;//no duplicates
    }

    //update height of root
    x->ht=maxi(height(x->l),height(x->r))+1;

    int bf=getBal(x);

    if(bf<-1 && key<x->l->key){
        //ll case
        return rightRot(x);
    }
    else if(bf<-1 && key>x->l->key){
        //lr case
        x->l=leftRot(x->l);
        return rightRot(x);
    }
    else if(bf>1 && key<x->r->key){
        //rl case
        x->r=rightRot(x->r);
        return leftRot(x);
    }
    else if(bf>1 && key>x->r->key){
        //rr case
        return leftRot(x);
    }

    return x;
}

N*minNode(N*x){
    while(x->l){
        x=x->l;
    }
    return x;
}

N*delete(N*x,int key){
    if(x->key<key){
        x->r=delete(x->r,key);
    }
    else if(x->key>key){
        x->l=delete(x->l,key);
    }
    else{
        if(!x->l && !x->r){
            return NULL;
        }
        else if(!x->l)return x->r;
        else if(!x->r)return x->l;
        else{
            N*y=minNode(x->r);
            x->key=y->key;
            x->r=delete(x->r,y->key);
        }
    }
    //instead of directly return root here
    
    //update ht
    x->ht=maxi(height(x->l),height(x->r))+1;

    int bf=getBal(x);

    if(bf<-1 && getBal(x->l)<=0){
        //LL
    }
    if(bf<-1 && getBal(x->l)>0){
        //LR
    }
    if(bf>1 && getBal(x->r)<=0){
        //RL
    }
    if(bf>1 && getBal(x->r)>0){
        //RR
    }

    return x;
}

N*search(N*x,int k){
    N*ans=NULL;
    while(x){
        if(x->key==k){
            ans=x;break;
        }
        else if(x->key<k){
            x=x->r;
        }
        else if(x->key>k){
            x=x->l;
        }
    }
    if(ans){
        printf("TRUE\n");
    }
    else printf("FALSE\n");

    return ans;
}
N*search2(N*x,int k){
    N*ans=NULL;
    while(x){
        if(x->key==k){
            ans=x;break;
        }
        else if(x->key<k){
            x=x->r;
        }
        else if(x->key>k){
            x=x->l;
        }
    }
    return ans;
}
void printTree(N*x){
    if(!x)return;
    printf("%d",x->key);
    printf("(");
    if(x->l){
        printTree(x->l);
    }
    printf(")");
    printf("(");
    if(x->r){
        printTree(x->r);
    }
    printf(")");
}


int main(){
    bst t;
    t.root=NULL;
    char cmd;
    while(1){
        scanf("%c",&cmd);
        if(cmd=='i'){
            int key;scanf("%d",&key);
            t.root=insert(t.root,key);
        }
        else if(cmd=='s'){
            int key;scanf("%d",&key);
            search(t.root,key);
        }
        else if(cmd=='p'){
            printf("(");printTree(t.root);printf(")");
            printf("\n");
        }
        else if(cmd=='b'){
            int k;scanf("%d",&k);
            N*y=search2(t.root,k);
            if(!y){
                printf("FALSE\n");
            }
            else{
                printf("%d\n",-1*getBal(y));
            }
        }
        else if(cmd=='e')break;
    }
    getchar();
}