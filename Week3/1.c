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

void heapify(item*arr,int i,int size){
    int mini=i;
    int left=2*i+1,right=2*i+2;
    if(left<size && arr[left].dis<arr[mini].dis)mini=left;
    if(right<size && arr[right].dis<arr[mini].dis)mini=right;
    if(i!=mini){
        //swap i,mini
        int temp;
        temp=arr[i].dis;arr[i].dis=arr[mini].dis;arr[mini].dis=temp;
        temp=arr[i].node;arr[i].node=arr[mini].node;arr[mini].node=temp;

        heapify(arr,mini,size);
    }
}

//create a minHeap based on dis
void HS(item*pq,int n){
    for(int i=(n/2)-1;i>=0;i--)heapify(pq,i,n);
}

void pqPush(item*pq,int *k,int dis,int node){
    pq[*k].dis=dis;pq[*k].node=node;
    int i=*k;
    (*k)++;
    while(i>0 && pq[(i-1)/2].dis>dis){
        int temp;
        temp=pq[(i-1)/2].dis;pq[(i-1)/2].dis=pq[i].dis;pq[i].dis=temp;
        temp=pq[(i-1)/2].node;pq[(i-1)/2].node=pq[i].node;pq[i].node=temp;

        i=(i-1)/2;
    }
}

item pqPop(item *pq,int *k){
    item bruh;
    if((*k)==0){
        bruh.dis=-1;bruh.node=-1;return bruh;
    }
    bruh.dis=pq[0].dis;bruh.node=pq[0].node;
    
    //delete the 0th element by swapping with (*k)-1 th element
    int temp;
    temp=pq[0].dis;pq[0].dis=pq[(*k)-1].dis;pq[(*k)-1].dis=temp;
    temp=pq[0].node;pq[0].node=pq[(*k)-1].node;pq[(*k)-1].node=temp;

    (*k)--;
    heapify(pq,0,*k);
    return bruh;
}

int pqisEmpty(int k){
    return k==0;
}

item pqTop(item*pq,int *k){
    item bruh;
    if((*k)==0){
        bruh.dis=-1;bruh.node=-1;
        return bruh;
    }
    bruh.dis=pq[0].dis;bruh.node=pq[0].node;
    return bruh;
}


void dijkstras(N**adj,item *pq,int *dist,int *k,int n,int src){
    dist[src]=0;
    pqPush(pq,k,0,src);
    while(!pqisEmpty(*k)){
        item bruh=pqPop(pq,k);
        int dis=bruh.dis,node=bruh.node;
        if(dis>dist[node])continue;
        for(N*x=adj[node];x;x=x->next){
            int wt=x->wt,adjN=x->key;
            if(dis+wt<dist[adjN]){
                dist[adjN]=dis+wt;
                pqPush(pq,k,dist[adjN],adjN);
            }
        }
    }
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
    
    item pq[1000];int k=0;

    dijkstras(adj,pq,dist,&k,n,src);

    for(int i=1;i<n+1;i++){
        if(dist[i]==INT_MAX)printf("-1 ");
        else{
            printf("%d ",dist[i]);
        }
    }
    printf("\n");
}