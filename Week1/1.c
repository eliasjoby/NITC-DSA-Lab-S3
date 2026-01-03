#include<stdio.h>
#include<stdlib.h>
#include<limits.h>

typedef struct node{
    int key;
    struct node*left;struct node*right;
}N;

typedef struct Tree{
    struct node*root;
}T;

//push
//pop
//top
//isempty

void push(N* *q,int *tail,N* val){
    (*tail)++;
    q[*tail]=val;
}

N* pop(N* *q,int *tail){
    if(*tail==-1)return NULL;
    N* val=q[0];
    for(int i=0;i<=*tail-1;i++){
        q[i]=q[i+1];
    }
    (*tail)--;
    return val;
}

N* top(N* *q,int *tail){
    if(*tail==-1)return NULL;
    return q[0];
}

int isEmpty(int *tail){
    return *tail==-1;
}

int size(int *tail){
    return *tail+1;
}

N*createNode(int val){
    N*node=(N*)malloc(sizeof(N));
    node->key=val;node->left=NULL;node->right=NULL;
    return node;
}

N*build(int*pre,int*in,int preSt,int preEnd,int inSt,int inEnd,int*inMp,int n){
    if(preSt>preEnd || inSt>inEnd || preSt>=n || inSt>=n || preEnd<0 || inEnd<0)return NULL;
    N*node=createNode(pre[preSt]);
    int idx=inMp[node->key];
    int rem=idx-inSt;
    node->left=build(pre,in,preSt+1,preSt+rem,inSt,idx-1,inMp,n);
    node->right=build(pre,in,preSt+rem+1,preEnd,idx+1,inEnd,inMp,n);

    return node;
}

void postOrder(N*x){
    if(!x)return;
    postOrder(x->left);
    postOrder(x->right);
    printf("%d ",x->key);
}

void zigzag(N*x){
    N* q[1000];
    int tail=-1;

    push(q,&tail,x);
    int flag=0;
    while(!isEmpty(&tail)){
        int n=size(&tail);
        int arr[1000];int j=0;
        for(int i=0;i<n;i++){
            N*node=pop(q,&tail);
            arr[j++]=node->key;
            if(node->left)push(q,&tail,node->left);
            if(node->right)push(q,&tail,node->right);
        }
        if(flag){
            for(int i=0;i<j;i++)printf("%d ",arr[i]);
        }
        else{
            for(int i=j-1;i>=0;i--)printf("%d ",arr[i]);
        }
        flag^=1;
        // printf("\n");
    }
}

void levelMax(N*x){
    N*q[1000];
    int tail=-1;
    push(q,&tail,x);
    while(!isEmpty(&tail)){
        int n=size(&tail);
        int maxi=INT_MIN;
        for(int i=0;i<n;i++){
            N*node=pop(q,&tail);
            if(node->key>maxi)maxi=node->key;
            if(node->left)push(q,&tail,node->left);
            if(node->right)push(q,&tail,node->right);
        }
        printf("%d ",maxi);
    }
}

int main(){
    int n;scanf("%d",&n);
    int pre[n],in[n];
    for(int i=0;i<n;i++)scanf("%d",&in[i]);
    for(int i=0;i<n;i++)scanf("%d",&pre[i]);

    //create an inMp
    int maxi=0;
    for(int i=0;i<n;i++){
        if(in[i]>maxi)maxi=in[i];
    }
    int inMp[maxi+1];
    for(int i=0;i<maxi+1;i++)inMp[i]=-1;
    for(int i=0;i<n;i++){
        inMp[in[i]]=i;
    }
    T t;
    t.root=build(pre,in,0,n-1,0,n-1,inMp,n);
    while(1){
        getchar();
        char c;
        scanf("%c",&c);
        if(c=='p'){
            postOrder(t.root);printf("\n");
        }
        else if(c=='z'){
            zigzag(t.root);printf("\n");
        }
        else if(c=='m'){
            levelMax(t.root);printf("\n");
        }
        else break;
    }
}