#include<iostream>
#include<bits/stdc++.h>

using namespace std;
int n=10;

//tarjan for bridges
int timer=1;
void dfs(int u,int par,vector<int>&vis,vector<vector<int>>&adj,vector<int>&time,vector<int>&low,vector<vector<int>>&final){
    vis[u]=1;
    time[u]=low[u]=timer++;
    for(int v:adj[u]){
        if(v==par)continue;
        if(!vis[v]){
            dfs(v,u,vis,adj,time,low,final);
            low[u]=min(low[u],low[v]);
            //condn to check for bridge
            if(low[v]>time[u]){
                final.push_back({u,v});
            }
        }
        else{
            low[u]=min(low[u],time[v]);
        }
    }
}

//tarjan for Articulation Point
vector<int>dfs2(int u,int par,vector<int>&vis,vector<vector<int>>&adj,vector<int>&time,vector<int>&low,vector<int>final){
    vis[u]=1;
    time[u]=low[u]=timer++;
    int child=0;
    for(int v:adj[u]){
        if(v==par)continue;
        if(!vis[v]){
            child++;
            dfs2(v,u,vis,adj,time,low,final);
            low[u]=min(low[u],low[v]);
            //check for non root
            if(low[v]>=time[u] && par!=-1){
                final.push_back(u);
            }
        }
        else{
            low[u]=min(low[u],time[v]);
        }
    }
    if(child>1 && par==-1)final.push_back(u);
}

//tarjan for SCC

int timer=1;
vector<bool>inSt(n,false);
stack<int>st;

void dfs3(int u,vector<int>&time,vector<int>&low,vector<vector<int>>&adj,vector<vector<int>>&final){
    time[u]=low[u]=timer++;
    st.push(u);
    inSt[u]=true;
    for(int v:adj[u]){
        if(time[v]==-1){
            dfs3(v,time,low,adj);
            low[u]=min(low[u],low[v]);
        }
        else{
            low[u]=min(low[u],time[v]);
        }
    }
    //check if u is the head of the scc
    if(low[u]==time[u]){
        vector<int>scc;
        while(1){
            int node=st.top();st.pop();
            inSt[node]=false;
            scc.push_back(node);
            if(node==u)break;
        }
        sort(scc.begin(),scc.end());
        final.push_back(scc);
    }
}




int main(){

}