#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>
#include<string.h>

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
    if(!(*head)){
        (*head)=node;
    }
    else{
        node->next=*head;
        (*head)=node;
    }
}

void pushQ(int*q,int *tail,int val){
    q[++(*tail)]=val;
}

int topQ(int *q,int *tail){
    if(*tail==-1)return -1;
    else{
        return q[0];
    }
}

int popQ(int *q,int *tail){
    if(*tail==-1)return -1;
    int val=q[0];
    for(int i=1;i<=*tail;i++){
        q[i-1]=q[i];
    }
    (*tail)--;
    return val;
}

int isEmptyQ(int *tail){
    return *tail==-1;
}

int sizeQ(int *tail){
    if(*tail==-1)return 0;
    return (*tail)+1;
}

void levelOrderTraversal(N**adj,int n){
    int vis[n];for(int i=0;i<n;i++)vis[i]=0;

    int q[1000];int tail=-1;
    vis[0]=1;
    pushQ(q,&tail,0);
    int level=0;
    while(!isEmptyQ(&tail)){
        int m=sizeQ(&tail);
        printf("Level %d: ",level++);
        for(int i=0;i<m;i++){
            int node=popQ(q,&tail);
            printf("%d ",node);
            
            for(N*x=adj[node];x;x=x->next){
                if(!vis[x->key]){
                    vis[x->key]=1;
                    pushQ(q,&tail,x->key);
                }
            }
        }
        printf("\n");
    }
}

void dfs2(int node,int *vis,N**adj,int n){
    vis[node]=1;
    for(N*x=adj[node];x;x=x->next){
        int i=x->key;
        if(!vis[i])dfs2(i,vis,adj,n);
    }
}
int noConnComp(N**adj,int n){
    int cnt=0;
    int vis[n];for(int i=0;i<n;i++)vis[i]=0;

    for(int i=0;i<n;i++){
        if(!vis[i]){
            cnt++;
            dfs2(i,vis,adj,n);
        }
    }
    return cnt;
}

void degrees(N**adj,int n){
    printf("Degrees: ");
    int flag=1;
    for(int i=0;i<n;i++){
        int cnt=0;
        for(N*x=adj[i];x;x=x->next)cnt++;
        if((cnt%2)!=0)flag=0;
        printf("%d:%d",i,cnt);
        if(i!=n-1)printf(", ");
    }
    int ncc=noConnComp(adj,n);
    if(ncc>1)flag=0;
    if(!flag)printf(" -1\n");
    else printf(" 1\n");
}

void dfs(int node,int parent,int*parArr,int *vis,N**adj,int n){
    vis[node]=1;
    parArr[node]=parent;
    for(N*x=adj[node];x;x=x->next){
        int i=x->key;
        if(!vis[i]){
            dfs(i,node,parArr,vis,adj,n);
        }
    }
}

int findCycle(int node,int*par,int *vis,N**adj,int n){
    vis[node]=1;
    for(N*x=adj[node];x;x=x->next){
        int i=x->key;
        if(!vis[i]){
            if(findCycle(i,par,vis,adj,n))return 1;
        }
        else if(i!=par[node])return 1;
    }
    return 0;
}

int cycleCheck(N**adj,int n){
    int vis[n];for(int i=0;i<n;i++)vis[i]=0;
    int par[n];for(int i=0;i<n;i++)par[i]=-1;

    for(int i=0;i<n;i++){
        if(!vis[i])dfs(0,-1,par,vis,adj,n);
    }

    for(int i=0;i<n;i++)vis[i]=0;

    for(int i=0;i<n;i++){
        if(!vis[i]){
            if(findCycle(i,par,vis,adj,n))return 1;
        }
    }
    return -1;
}

int treeCheck(N**adj,int n){
    int cycle=cycleCheck(adj,n);
    int ncc=noConnComp(adj,n);
    
    return cycle==-1 && ncc==1;
}

int main(){
    int n;scanf("%d",&n);
    N*adj[n];
    for(int i=0;i<n;i++)adj[i]=NULL;
    //* Dont forget to initialise the adj list to NULL !!! */
    for(int i=0;i<n;i++){
        char c;
        while((c=getchar())!='[');
        while((c=getchar())!=']'){
            if(isdigit(c)){
                int j=atoi(&c);
                addNode(&adj[i],j);
            }
        }
        getchar();
    }
    //adj list created

    while(1){
        char c;scanf("%c",&c);
        if(c=='a'){
            levelOrderTraversal(adj,n);
        }
        else if(c=='b'){
            degrees(adj,n);
        }
        else if(c=='c'){
            printf("%d\n",cycleCheck(adj,n));
        }
        else if(c=='d'){
            if(treeCheck(adj,n))printf("1\n");
            else printf("-1\n");
        }
        else if(c=='x')break;
    }
}
