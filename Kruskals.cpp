#include<iostream>
#include<bits/stdc++.h>

using namespace std;

class DSU{
    vector<int>par,size;
    int n;
public:
    DSU(int n){
        size.resize(n+1,1);
        par.resize(n+1);
        for(int i=0;i<n+1;i++)par[i]=i;
    }
    int findPar(int i){
        if(i==par[i])return i;
        par[i]=findPar(par[i]);
        return par[i];
    }
    void unionBySize(int u,int v){
        int pu=findPar(u),pv=findPar(v);
        if(pu==pv)return;
        if(size[pu]<size[pv]){
            par[pu]=pv;
            size[pv]+=size[pu];
        }
        else{
            par[pv]=pu;
            size[pu]+=size[pv];
        }
    }
};

int Kruskals(vector<vector<int>>&adj){
    int n=adj.size();
    vector<tuple<int,int,int>>edges;
    for(int i=0;i<n;i++){
        int wt=adj[i][0],adjN=adj[i][1];
        if(i<adjN){
            edges.push_back({wt,i,adjN});
        }
    }

    sort(edges.begin(),edges.end());
    DSU ds(n);

    int sum=0;

    for(auto it:edges){
        int wt=get<0>(it),u=get<1>(it),v=get<2>(it);
        if(ds.findPar(u)!=ds.findPar(v)){
            sum+=wt;
            ds.unionBySize(u,v);
        }
    }
}

int main(){

}