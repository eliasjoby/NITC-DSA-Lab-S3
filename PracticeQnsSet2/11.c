#include<stdio.h>
#include<stdlib.h>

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

int main(){
    T t;
    t.root=NULL;

    t.root=insert((t.root),6);
    t.root=insert((t.root),5);
    t.root=insert((t.root),1);
    t.root=insert((t.root),2);
    t.root=insert((t.root),3);
    t.root=insert((t.root),4);
    t.root=insert((t.root),7);

    int cnt=0;
    inorder((t.root),&cnt);
    printf("Total leaf Nodes: %d\n",cnt);
}