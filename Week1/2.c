#include<stdio.h>
#include<stdlib.h>
#include<limits.h>
#include<string.h>

typedef struct node{
    int modelNo;
    char modelName[100];
    float price;

    struct node*left;
    struct node*right;
}N;

typedef struct tree{
    struct node*root;
}T;

N*createNode(int modelNoVal,char modelNameVal[100],float priceVal){
    N*node=(N*)malloc(sizeof(N));
    node->modelNo=modelNoVal;
    strcpy(node->modelName,modelNameVal);
    node->price=priceVal;

    node->left=NULL;node->right=NULL;
    return node;
}

N*build(N*x,int modelNoVal,char modelNameVal[100],float priceVal){
    if(!x){
        N*node=createNode(modelNoVal,modelNameVal,priceVal);
        return node;
    }
    if(x->modelNo<modelNoVal){
        x->right=build(x->right,modelNoVal,modelNameVal,priceVal);
    }
    else{
        x->left=build(x->left,modelNoVal,modelNameVal,priceVal);
    }
    return x;
}

N*minElt(N*x){
    while(x->left){
        x=x->left;
    }
    return x;
}

N* delete(N*x,int k){
    if(x->modelNo<k){
        x->right=delete(x->right,k);
    }
    else if(x->modelNo>k){
        x->left=delete(x->left,k);
    }
    else{
        printf("%d %s %.0f\n",x->modelNo,x->modelName,x->price);
        if(!x->left && !x->right)return NULL;
        else if(!x->left){
            return x->right;
        }
        else if(!x->right){
            return x->left;
        }
        else{
            N*y=minElt(x->right);
            x->modelNo=y->modelNo;
            strcpy(x->modelName,y->modelName);
            x->price=y->price;
            x->right=delete(x->right,y->modelNo);
        }
    }
    return x;
}

N*search(N*x,int k){
    if(!x)return NULL;
    if(x->modelNo==k)return x;
    N*lR=search(x->left,k);
    N*rR=search(x->right,k);
    if(lR)return lR;
    else if(rR)return rR;
    return NULL;
}

N*search2(N*x,int k){
    if(!x)return NULL;
    if(x->modelNo==k)return x;
    else if(x->modelNo<k)return search2(x->right,k);
    else return search2(x->left,k);
}

void inorder(N*x){
    if(!x)return;
    inorder(x->left);
    printf("%d %s %.0f\n",x->modelNo,x->modelName,x->price);
    inorder(x->right);
}

void preorder(N*x){
    if(!x)return;
    printf("%d %s %.0f\n",x->modelNo,x->modelName,x->price);
    preorder(x->left);
    preorder(x->right);
}

void postorder(N*x){
    if(!x)return;
    postorder(x->left);
    postorder(x->right);
    printf("%d %s %.0f\n",x->modelNo,x->modelName,x->price);
}

N*change(N*x,int k,int newPrice){
    if(!x)return NULL;
    if(x->modelNo==k){
        x->price=newPrice;
        return x;
    }
    x->left=change(x->left,k,newPrice);
    x->right=change(x->right,k,newPrice);
    return x;
}
//This is more suitable for a BT, for a bst, this is a waste of TC since we dfs into every single node in the tree

N*change2(N*x,int k,int newPrice){
    if(!x)return NULL;
    if(x->modelNo<k){
        x->right=change2(x->right,k,newPrice);
    }
    else if(x->modelNo>k){
        x->left=change2(x->left,k,newPrice);
    }
    else{
        x->price=newPrice;
    }
    return x;
}

//More suitable for a bst

int main(){
    T t;
    t.root=NULL;
    while(1){
        // printf("Enter choice and corresponding action: ");
        char c;scanf("%c",&c);
        if(c=='a'){
            int modelNoVal;char modelNameVal[100];float priceVal;
            scanf("%d %s %f",&modelNoVal,modelNameVal,&priceVal);
            t.root=build(t.root,modelNoVal,modelNameVal,priceVal);
        }
        else if(c=='d'){
            int k;scanf("%d",&k);
            N*node=search(t.root,k);
            if(!node)printf("-1\n");
            else delete(t.root,node->modelNo);
        }
        else if(c=='s'){
            int k;scanf("%d",&k);
            N*node=search(t.root,k);
            if(node)printf("%d %s %.0f\n",node->modelNo,node->modelName,node->price);
            else printf("-1\n");
        }
        else if(c=='i'){
            inorder(t.root);
        }
        else if(c=='p'){
            preorder(t.root);
        }
        else if(c=='t'){
            postorder(t.root);
        }
        else if(c=='m'){
            int k,newPrice;
            scanf("%d %d",&k,&newPrice);
            change2(t.root,k,newPrice);
            N*node=search(t.root,k);
            printf("%d %s %.0f\n",node->modelNo,node->modelName,node->price);
        }
        else if(c=='e')break;
        getchar();
    }
}