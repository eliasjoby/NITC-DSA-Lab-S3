#include<stdio.h>
#include<stdlib.h>


typedef struct node{
    int key;
    struct node*next;
}N;

N*createNode(int val){
    N*node=(N*)malloc(sizeof(N));
    node->key=val;
    node->next=NULL;
    return node;
}

void addNode(N**head,int val){
    N*node=createNode(val);
    if(!(*head))(*head)=node;
    else{
        node->next=(*head);
        (*head)=node;
    }
}

int mini(int a,int b){
    int ans=a;
    if(b<ans)ans=b;
    return ans;
}

void dfs_AP(int u,int par,int*low,int*time,N**adj,int *vis,int *timer){
    vis[u]=1;
    low[u]=time[u]=(*timer)++;
    int child=0;
    for(N*x=adj[u];x;x=x->next){
        int v=x->key;
        if(v==par)continue;
        if(!vis[v]){
            dfs_AP(v,u,low,time,adj,vis,timer);
            child++;
            low[u]=mini(low[u],low[v]);
            if(low[v]>=time[u] && par!=-1){
                printf("AP found : %d\n",u);
            }
        }
        else{
            low[u]=mini(low[u],time[v]);
        }
    }
    if(child>1 && par==-1)printf("AP found : %d\n",u);
}

void dfs_Bridge(int u,int par,int*low,int*time,N**adj,int*vis,int*timer){
    vis[u]=1;
    low[u]=time[u]=(*timer)++;
    for(N*x=adj[u];x;x=x->next){
        int v=x->key;
        if(v==par)continue;
        if(!vis[v]){
            dfs_Bridge(v,u,low,time,adj,vis,timer);
            low[u]=mini(low[u],low[v]);
            if(low[v]>time[u]){
                printf("Bridge found %d->%d\n",u,v);
            }
        }
        else{
            low[u]=mini(low[u],time[v]);
        }
    }
}

int main(){
 
    int n = 6;
    N* adj[n];
    for(int i=0;i<n;i++) adj[i]=NULL;

    // add edges (undirected)
    addNode(&adj[0],1); addNode(&adj[1],0);
    addNode(&adj[0],2); addNode(&adj[2],0);
    addNode(&adj[1],3); addNode(&adj[3],1);
    addNode(&adj[1],4); addNode(&adj[4],1);
    addNode(&adj[4],5); addNode(&adj[5],4);


    int timer=1;
    int low[10],time[10],vis[10];
    for(int i=0;i<10;i++){
        low[i]=time[i]=-1;
        vis[i]=0;
    }
    dfs_Bridge(0,-1,low,time,adj,vis,&timer);

}