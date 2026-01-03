#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>
#include<limits.h>


typedef struct node{
    int key;
    struct node*l;
    struct node*r;
}N;

typedef struct BST{
    struct node*root;
}BST;

N*createNode(int val){
    N*node=(N*)malloc(sizeof(N));
    node->key=val;
    node->l=NULL;node->r=NULL;
    return node;
}

N*insert(N*x,int key){
    if(!x){
        N*node=createNode(key);
        return node;
    }
    if(key<x->key){
        x->l=insert(x->l,key);
    }
    else x->r=insert(x->r,key);
    return x;
}

N*findSucc(N*x){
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
        if(!x->l)return x->r;
        if(!x->r)return x->l;
        N*y=findSucc(x->r);
        x->key=y->key;
        x->r=delete(x->r,y->key);
    }
    return x;
}

N*findKSmallestEltInBST(N*x,int k,int *cnt){
    if(!x)return NULL;
    N*leftVal=findKSmallestEltInBST(x->l,k,cnt);
    if(leftVal)return leftVal;
    if(((*cnt)++)==k)return x;
    N*rightVal=findKSmallestEltInBST(x->r,k,cnt);
    return rightVal;
}

N*findMax(N*x){
    while(x->r)x=x->r;
    return x;
}

N*findPre(N*x,int y){
    N*pre=NULL;
    while(x){
        if(x->key<y){
            pre=x;
            x=x->r;
        }
        else x=x->l;
    }
    return pre;
}

N*search(N*x,int y){
    if(!x || x->key==y)return x;
    if(x->key>y)return search(x->l,y);
    else return search(x->r,y);
}

N*findPredecessor(N*x,int y){
    N*yNode=search(x,y);
    if(yNode->l){
        return findMax(yNode->l);
    }
    else{
        return findPre(x,y);
    }
}

void printSubTree(N*x){
    if(!x)return;
    printf("%d",x->key);
    if(x->l){
        printf("(");
        printSubTree(x->l);
        printf(")");
    }
    if(x->r){
        printf("(");
        printSubTree(x->r);
        printf(")");
    }
}

N*ParToBST(char **s){
    if((**s)=='\0')return NULL;
    
    if((**s)=='(')(*s)++;

    int num=0,valid=0;
    while(isdigit(**s)){
        num=num*10+((**s)-'0');
        (*s)++;
        valid=1;
    }
    if(!valid)return NULL;
    N*node=createNode(num);
    if((**s)=='('){
        (*s)++;
        node->l=ParToBST(s);
        if((**s)==')')(*s)++;
    }
    if((**s)=='('){
        (*s)++;
        node->r=ParToBST(s);
        if((**s)==')')(*s)++;
    }
    return node;
}

int verifyBST(N*x,int mini,int maxi){
    if(!x)return 1;
    if(x->key<=mini || x->key>=maxi)return 0;

    return (verifyBST(x->l,mini,x->key) & verifyBST(x->r,x->key,maxi));
}

int main(){
    BST t;
    t.root=NULL;

    // int values[10] = {50, 30, 70, 20, 40, 60, 80, 35, 65, 75};
    // for (int i = 0; i < 10; i++) {
    //     t.root = insert(t.root, values[i]);
    // }
    char str[50]="50(30(20)(40(35)))(70(60()(65))(80(75)))";
    char*p=str;
    t.root=ParToBST(&p);
    printf("The result of BST: %d\n",verifyBST(t.root,INT_MIN,INT_MAX));
}