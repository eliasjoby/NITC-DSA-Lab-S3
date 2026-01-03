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

N* inorder(N*x,int val){
    if(!x)return NULL;
    N*res1=inorder(x->left,val);
    if(res1)return res1;
    if(x->key==val)return x;
    N*res2=inorder(x->right,val);
    if(res2)return res2;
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

void printPath(int *path,int*base){
    int n=path-base;
    for(int i=0;i<n;i++)printf("%d ",base[i]);
    printf("\n");
}

void printAllPaths(N*x,int **path,int *base){
    if(!x)return;
    (**path)=x->key;
    (*path)++;
    if(isLeaf(x)){
        printPath(*path,base);
    }
    printAllPaths(x->left,path,base);
    printAllPaths(x->right,path,base);
    (*path)--;
}

int main(){
    T t;
    t.root=NULL;

    char str[100]="6(5(1()(2()(3()(4)))))(7)";

    t.root=ParToBST(str);

    printf("All the paths are :-\n");
    int ans[1000];
    int*p=ans;
    int len=0;
    printAllPaths(t.root,&p,p);
}