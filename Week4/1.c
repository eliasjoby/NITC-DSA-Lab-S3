#include<stdio.h>
#include<stdlib.h>

typedef struct node{
    int key;
    int wt;
    struct node*next;
}N;

typedef struct item{
    int u;int v;
    int wt;
}item;

N*createNode(int val,int wt){
    N*node=(N*)malloc(sizeof(N));
    node->key=val;node->wt=wt;node->next=NULL;
    return node;
}

void addNode(N**head,int val,int wt){
    N*node=createNode(val,wt);
    if(!(*head))(*head)=node;
    else{
        node->next=(*head);
        (*head)=node;
    }
}

void heapify(item*pq,int i,int size){
    int mini=i;
    int l=2*i+1,r=2*i+2;
    if(l<size && pq[l].wt<pq[mini].wt)mini=l;
    if(r<size && pq[r].wt<pq[mini].wt)mini=r;

    if(i!=mini){
        item temp=pq[i];pq[i]=pq[mini];pq[mini]=temp;
        heapify(pq,mini,size);
    }
}

void HS(item*pq,int n){
    for(int i=(n/2)-1;i>=0;i--)heapify(pq,i,n);
}

void push(item*pq,int*k,int wt,int u,int v){
    item bruh;
    bruh.u=u;bruh.v=v;bruh.wt=wt;
    int i=(*k);
    pq[i]=bruh;
    (*k)++;
    while(i>0 && pq[(i-1)/2].wt>pq[i].wt){
        item temp=pq[(i-1)/2];pq[(i-1)/2]=pq[i];pq[i]=temp;
        i=(i-1)/2;
    }
}

item pop(item*pq,int *k){
    item bruh;
    if((*k)==0){
        bruh.u=-1;bruh.v=-1;bruh.wt=-1;return bruh;
    }
    bruh=pq[0];
    item temp=pq[0];pq[0]=pq[(*k)-1];pq[(*k)-1]=temp;
    (*k)--;
    heapify(pq,0,*k);
    return bruh;
}

item top(item *pq,int *k){
    item bruh;
    if((*k)==0){
        bruh.u=-1;bruh.v=-1;bruh.wt=-1;return bruh;
    }
    bruh=pq[0];
    return bruh;
}

int isEmpty(item *pq,int *k){
    return (*k)==0;
}

void prims1(N**adj,int n,int src){
    int vis[n];for(int i=0;i<n;i++)vis[i]=0;
    item pq[1000];int k=0;
    push(pq,&k,0,-1,src);
    int flag=0;
    int sum=0;
    while(!isEmpty(pq,&k)){
        flag++;
        item bruh=pop(pq,&k);
        int u=bruh.u,v=bruh.v,wt=bruh.wt;
        //extra check if v was already visited
        if(vis[v])continue;
        sum+=wt;
        int node=v;
        vis[node]=1;
        if(flag!=1)printf("%d %d (%d) ",u,v,wt);
        for(N*x=adj[node];x;x=x->next){
            int adjN=x->key,adjwt=x->wt;
            if(!vis[adjN]){
                push(pq,&k,adjwt,node,adjN);
            }
        }
    }
}

void prims2(N**adj,int n,int src){
    int vis[n];for(int i=0;i<n;i++)vis[i]=0;
    item pq[1000];int k=0;
    push(pq,&k,0,-1,src);
    int flag=0;
    int sum=0;
    while(!isEmpty(pq,&k)){
        flag++;
        item bruh=pop(pq,&k);
        int u=bruh.u,v=bruh.v,wt=bruh.wt;
        if(vis[v])continue;     
        sum+=wt;
        int node=v;
        vis[node]=1;
        // if(flag!=1)printf("%d %d (%d) ",u,v,sum);
        for(N*x=adj[node];x;x=x->next){
            int adjN=x->key,adjwt=x->wt;
            if(!vis[adjN]){
                push(pq,&k,adjwt,node,adjN);
            }
        }
    }
    printf("%d\n",sum);
}

void FW(int **mst,int n,int**next){
    for(int k=0;k<n;k++){
        for(int i=0;i<n;i++){
            for(int j=0;j<n;j++){
                if(mst[i][k]+mst[k][j]<mst[i][j]){
                    mst[i][j]=mst[i][k]+mst[k][j];
                    next[i][j]=next[i][k];
                }
            }
        }
    }
}

void prims3(N**adj,int n,int src,int dest){

    int**mst=(int**)malloc(n*sizeof(int*));
    for(int i=0;i<n;i++)mst[i]=(int*)malloc(n*sizeof(int));
    for(int i=0;i<n;i++)for(int j=0;j<n;j++)mst[i][j]=-1;

    int vis[n];for(int i=0;i<n;i++)vis[i]=0;
    item pq[1000];int k=0;
    push(pq,&k,0,-1,src);
    int flag=0;
    int sum=0;
    while(!isEmpty(pq,&k)){
        flag++;
        item bruh=pop(pq,&k);
        int u=bruh.u,v=bruh.v,wt=bruh.wt;
        if(vis[v])continue;
        sum+=wt;
        int node=v;
        vis[node]=1;
        if(flag!=1){
            mst[u][v]=wt;
            mst[v][u]=wt;
        }
        for(N*x=adj[node];x;x=x->next){
            int adjN=x->key,adjwt=x->wt;
            if(!vis[adjN]){
                push(pq,&k,adjwt,node,adjN);
            }
        }
    }
    
    //prepare mst matrix for FW
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            if(mst[i][j]==-1)mst[i][j]=1e9;
            if(i==j)mst[i][j]=0;
        }
    }
    int**next=(int**)malloc(n*sizeof(int*));
    for(int i=0;i<n;i++)next[i]=(int*)malloc(n*sizeof(int));
    for(int i=0;i<n;i++)for(int j=0;j<n;j++)next[i][j]=-1;

    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            if(mst[i][j]!=1e9 && i!=j){
                next[i][j]=j;
            }
        }
    }
    FW(mst,n,next);

    int node=src;
    while(node!=dest){
        printf("%d ",node);
        node=next[node][dest];
        if(node==-1){
            printf("No path exists !!\n");return;
        }
    }
    printf("%d ",dest);
}

int main(){
    int n;scanf("%d",&n);
    int**mat=(int**)malloc(n*sizeof(int*));
    for(int i=0;i<n;i++){
        mat[i]=(int*)malloc(n*sizeof(int));
    }

    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            scanf("%d",&mat[i][j]);
        }
    }

    N*adj[n];
    for(int i=0;i<n;i++)adj[i]=NULL;

    int member=-1;

    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            if(mat[i][j]==0)continue;
            addNode(&adj[i],j,mat[i][j]);
            if(member==-1){
                member=i;
            }
        }
    }

    while(1){
        getchar();
        char ch;scanf("%c",&ch);
        if(ch=='s'){
            int src;scanf("%d",&src);
            prims1(adj,n,src);
            printf("\n");
        }
        else if(ch=='b'){
            prims2(adj,n,member);
        }
        else if(ch=='c'){
            int src,dest;
            scanf("%d%d",&src,&dest);
            printf("Path: ");
            prims3(adj,n,src,dest);
            printf("\n");
        }
        else if(ch=='e')break;
    }
}