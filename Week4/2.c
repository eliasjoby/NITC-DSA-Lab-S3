#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>

typedef struct dsu{
    int par[1000];
    int size[1000];
}dsu;

typedef struct item{
    int wt;int u;int v;
}item;

int findPar(dsu *ds,int u){
    if(ds->par[u]==u)return u;
    ds->par[u]=findPar(ds,ds->par[u]);
    return ds->par[u];
}

void unionBySize(dsu *ds,int u,int v){
    int pu=findPar(ds,u),pv=findPar(ds,v);
    if(pu==pv)return;
    if(ds->size[pu]<ds->size[pv]){
        //union pu under pv
        ds->size[pv]+=ds->size[pu];
        ds->par[pu]=pv;
    }
    else{
        //pv under pu
        ds->size[pu]+=ds->size[pv];
        ds->par[pv]=pu;
    }
}

int Partition(item*arr,int l,int r){
    int x=arr[r].wt;
    int i=l-1;
    for(int j=l;j<r;j++){
        if(arr[j].wt<x){
            i++;
            item temp=arr[i];arr[i]=arr[j];arr[j]=temp;
        }
    }
    item temp=arr[i+1];arr[i+1]=arr[r];arr[r]=temp;
    return i+1;
}

void QS(item *arr,int l,int r){
    if(l<r){
        int p=Partition(arr,l,r);
        QS(arr,l,p-1);
        QS(arr,p+1,r);
    }
}

void kruskals(item*edges,int k,dsu *ds,int n){
    //sort based on wt in edges
    QS(edges,0,k-1);
    int sum=0;
    for(int i=0;i<k;i++){
        item bruh=edges[i];
        int wt=bruh.wt,u=bruh.u,v=bruh.v;
        if(findPar(ds,u)!=findPar(ds,v)){
            sum+=wt;
            printf("%d %d\n",u,v);
            unionBySize(ds,u,v);
        }
    }
    printf("%d\n",sum);
}

int main(){
    int n;scanf("%d",&n);

    int**mat=(int**)malloc(n*sizeof(int*));
    for(int i=0;i<n;i++)mat[i]=(int*)malloc(n*sizeof(int));
    for(int i=0;i<n;i++)for(int j=0;j<n;j++)mat[i][j]=-1;

    int cnt[n];for(int i=0;i<n;i++)cnt[i]=0;

    getchar();
    for(int i=0;i<n;i++){
        int n1;
        scanf("%d",&n1);
        int n2=0;
        getchar();
        while(1){
            char ch=getchar();
            if(isdigit(ch)){
                n2=n2*10+(ch-'0');
            }
            else{
                mat[n1][n2]=1;
                cnt[n1]++;
                n2=0;
            }
            if(ch=='\n')break;
        }
    }

    for(int i=0;i<n;i++){
        int k=0;
        int v;scanf("%d",&v);//removing the lead from buffer
        
        for(int j=0;j<cnt[i];j++){
            while(mat[i][k]==-1 && k<n-1)k++;
            int wt;
            scanf("%d",&wt);
            mat[i][k]=wt;
            k++;
        }
        getchar();// /n at the end
    }

    //got the adj matrix, now create the edge list

    item edges[1000];int k=0;

    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            if(mat[i][j]!=-1 && i<j){
                edges[k].u=i;edges[k].v=j;edges[k].wt=mat[i][j];
                k++;
            }
        }
    }
    //edge list ready

    //create dsu

    dsu ds;
    for(int i=0;i<n;i++){
        ds.par[i]=i;
        ds.size[i]=1;
    }
    kruskals(edges,k,&ds,n);
}