#include<stdio.h>
#include<stdlib.h>

//create an adjacency list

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
    if(*head==NULL){
        *head=node;
    }
    else{
        node->next=*head;
        (*head)=node;
    }
}

void dfs(int i,int *vis,N**arr){
    vis[i]=1;
    for(N*x=arr[i];x;x=x->next){
        int node=x->key;
        if(!vis[node]){
            dfs(node,vis,arr);
        }
    }
}

int noOfConnComp(N**arr,int n){
    int vis[n+1];
    for(int i=1;i<n+1;i++)vis[i]=0;
    int cnt=0;
    for(int i=1;i<n+1;i++){
        if(!vis[i]){
            cnt++;
            dfs(i,vis,arr);
        }
    }
    return cnt;
}

void dfs2(int i,int *vis,N**arr){
    vis[i]=1;
    printf("%d ",i);
    for(N*x=arr[i];x;x=x->next){
        int node=x->key;
        if(!vis[node]){
            dfs2(node,vis,arr);
        }
    }
}

void printTravOrder(N**arr,int n){
    int vis[n+1];for(int i=1;i<n+1;i++)vis[i]=0;
    for(int i=1;i<n+1;i++){
        if(!vis[i]){
            dfs2(i,vis,arr);
            printf("\n");
        }
    }
}

void dfs3(int i,int *vis,N**arr,int *m){
    (*m)++;
    vis[i]=1;
    N*x=arr[i];
    for(N*x=arr[i];x;x=x->next){
        int node=x->key;
        if(!vis[node]){
            dfs3(node,vis,arr,m);
        }
    }
}

//Insertion Sort
void IS(int *arr,int n){
    for(int i=1;i<n;i++){
        int j=i-1,key=arr[i];
        while(j>=0 && key<arr[j]){
            arr[j+1]=arr[j];
            j--;
        }
        arr[j+1]=key;
    }
}

void sizeOfConnComp(N**arr,int n){
    int sizes[n];
    int k=0;
    for(int i=0;i<n;i++)sizes[i]=0;
    int vis[n+1];for(int i=1;i<n+1;i++)vis[i]=0;
    for(int i=1;i<n+1;i++){
        if(!vis[i]){
            int m=0;
            dfs3(i,vis,arr,&m);
            sizes[k++]=m;
        }
    }
    //sort the sizes array
    IS(sizes,k);
    for(int i=0;i<k;i++)printf("%d ",sizes[i]);
}

void allVerticesReachableFromV(N**arr,int n,int vertex){
    int vis[n+1];for(int i=1;i<n+1;i++)vis[i]=0;
    dfs2(vertex,vis,arr);
}

void pushQ(int *arr,int *tail,int val){
    (*tail)++;
    arr[*tail]=val;
}

int topQ(int *arr,int *tail){
    if((*tail)==-1)return -1;
    return arr[0];
}

int popQ(int *arr,int *tail){
    if((*tail)==-1)return -1;
    int val=arr[0];
    for(int i=1;i<=*tail;i++){
        arr[i-1]=arr[i];
    }
    (*tail)--;
    return val;
}

int isEmptyQ(int *tail){
    return *tail==-1;
}

void bfs(N**arr,int*par,int*vis,int n,int src){
    int q[1000];int tail=-1;
    pushQ(q,&tail,src);
    vis[src]=1;
    par[src]=-1;
    while(!isEmptyQ(&tail)){
        int node=popQ(q,&tail);
        // printf("%d ",node);
        for(N*x=arr[node];x;x=x->next){
            int i=x->key;
            if(!vis[i]){
                vis[i]=1;
                par[i]=node;
                pushQ(q,&tail,i);
            }
        }
    }
}

void shortestPathUV(N**arr,int n,int u,int v){
    int par[n+1];for(int i=0;i<n+1;i++)par[i]=-1;

    int vis[n+1];for(int i=1;i<n+1;i++)vis[i]=0;
    for(int i=1;i<n+1;i++){
        if(!vis[i])bfs(arr,par,vis,n,i);
    }

    int st[1000];int top=-1;
    st[++top]=v;
    int parent=par[v];
    while(parent!=-1){
        st[++top]=parent;
        parent=par[parent];
    }
    while(top!=-1){
        printf("%d ",st[top]);
        top--;
    }
}

int main(){
    int n;scanf("%d",&n);
    N*arr[n+1];
    for(int i=0;i<n+1;i++)arr[i]=NULL;
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            int k;
            scanf("%d",&k);
            if(k==1){
                addNode(&arr[i+1],j+1);
                addNode(&arr[j+1],i+1);
            }
        }
    }
    //adjacency list ready
    while(1){
        getchar();
        char c;scanf("%c",&c);
        if(c=='a'){
            printf("%d\n",noOfConnComp(arr,n));
        }
        else if(c=='b'){
            printTravOrder(arr,n);
        }
        else if(c=='c'){
            sizeOfConnComp(arr,n);printf("\n");
        }
        else if(c=='d'){
            int vertex;scanf("%d",&vertex);
            allVerticesReachableFromV(arr,n,vertex);
            printf("\n");
        }
        else if(c=='e'){
            int u,v;scanf("%d %d",&u,&v);
            shortestPathUV(arr,n,u,v);printf("\n");
        }
        else if(c=='x')break;
    }
}