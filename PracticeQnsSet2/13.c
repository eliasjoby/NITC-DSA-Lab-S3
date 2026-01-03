#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>
#include<string.h>

typedef struct node{
    int key;
    struct node*left;
    struct node*right;
}N;

typedef struct bst{
    struct node*root;
}T;

N*createNode(int val){
    N*node=(N*)malloc(sizeof(N));
    node->key=val;
    node->left=NULL;node->right=NULL;
    return node;
}

N*insert(N*x,int val){
    if(!x){
        N*node=createNode(val);return node;
    }
    if(x->key<val){
        x->right=insert(x->right,val);
    }
    else x->left=insert(x->left,val);

    return x;
}

int isLeaf(N*x){
    return (x->left==NULL && x->right==NULL);
}

void inorder(N*x,int*cnt){
    if(!x)return;
    inorder(x->left,cnt);
    if(isLeaf(x)){
        (*cnt)++;
    }
    inorder(x->right,cnt);
}

N*ParToBST(char *s){
    if(*s=='\0')return NULL;
    if(*s=='(')s++;
    if(*s=='(')s++;

    int num=0,sign=1,valid=0;
    if(*s=='-'){
        sign=-1;s++;
    }
    while(isdigit(*s)){
        num=num*10+(*s-'0');
        s++;
        valid=1;
    }
    if(!valid)return NULL;
    num*=sign;
    N*node=createNode(num);

    //lst
    if(*s=='('){
        s++;
        node->left=ParToBST(s);
        // if(*s==')')s++;
    }

    int temp=1;
    while(temp!=0){
        if(*s=='(')temp++;
        else if(*s==')')temp--;
        s++;
    }

    if(*s=='('){
        s++;
        node->right=ParToBST(s);
        if(*s==')')s++;
    }

    if(*s==')')s++;
    return node;
}

void cntNodesInLevelK(N*x,int level,int k,int *cnt){
    if(!x)return;
    if(level==k){
        (*cnt)++;
        return;
    }
    cntNodesInLevelK(x->left,level+1,k,cnt);
    cntNodesInLevelK(x->right,level+1,k,cnt);
}

int main(){
    T t;
    t.root=NULL;

    char str[100]="6(5(1()(2()(3()(4)))))(7)";

    t.root=ParToBST(str);

    int cnt=0;
    cntNodesInLevelK(t.root,0,1,&cnt);

    printf("No.of nodes in level 1 is : %d\n",cnt);
}