#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>
#include<limits.h>

typedef struct node{
    int key;
    int wt;
    struct node*next;
}N;

typedef struct item{
    int dis;
    int node;
}item;

N*createNode(int val,int wt){
    N*node=(N*)malloc(sizeof(N));
    node->key=val;
    node->next=NULL;
    node->wt=wt;
    return node;
}

void addNode(N**head,int val,int wt){
    N*node=createNode(val,wt);
    node->next=*head;
    (*head)=node;
}

void BF(){

}


int main(){
    int n;scanf("%d",&n);getchar();
    N*adj[n+1];for(int i=0;i<n+1;i++)adj[i]=NULL;

    int cnt[n+1];for(int i=0;i<n+1;i++)cnt[i]=0;

    int mat[n+1][n+1];for(int i=0;i<n+1;i++)for(int j=0;j<n+1;j++)mat[i][j]=0;

    //create adjacency matrix
    for(int i=0;i<n;i++){
        int n1=i+1;
        char c;int j=0;
        while(j<100 && (c=getchar())!='\n'){
            if(isdigit(c)){
                if(j==0){
                    j++;continue;
                }
                int num=atoi(&c);
                //number read
                // printf("Number read: %d\n",num);
                mat[n1][num]=1;
                mat[num][n1]=1;
                cnt[n1]++;
                j++;
            }
        }
    }

    for(int i=0;i<n;i++){
        int n1=i+1;

        int k=0;

        int num;scanf("%d",&num);
        for(int j=0;j<cnt[n1];j++){
            scanf("%d",&num);
            while(k<n+1 && mat[n1][k]==0)k++;
            mat[n1][k]=num;mat[k][n1]=num;
            k++;
        }
    }

    //convt adjMatrix to adjList

    for(int i=1;i<n+1;i++){
        for(int j=1;j<n+1;j++){
            if(mat[i][j]!=0){
                addNode(&adj[i],j,mat[i][j]);
            }
        }
    }

    int src;scanf("%d",&src);

    //now onto dijkstras

    int dist[n+1];for(int i=1;i<n+1;i++)dist[i]=INT_MAX;

    int par[n+1];for(int i=1;i<n+1;i++)par[i]=-1;
}