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

int ht(N*x){
    if(!x)return 0;
    int lh=ht(x->left),rh=ht(x->right);
    int maxi=lh;
    if(rh>maxi)maxi=rh;

    return maxi+1;
}

int main(){
    T t;
    t.root=NULL;

    char str[100]="6(5(1()(2()(3()(4)))))(7)";

    t.root=ParToBST(str);

    int cnt=0;
    inorder((t.root),&cnt);
    printf("Total leaf Nodes: %d\n",cnt);
    printf("Ht is: %d\n",ht(t.root));
}