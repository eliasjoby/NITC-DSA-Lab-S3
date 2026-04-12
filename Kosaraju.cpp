#include<iostream>
#include<bits/stdc++.h>

using namespace std;

void dfs1(int i,vector<int>&vis,stack<int>&st,vector<vector<int>>&adj){
    vis[i]=1;
    for(int node:adj[i]){
        if(!vis[node]){
            dfs1(node,vis,st,adj);
        }
    }
    st.push(i);
}

void dfs2(int i,vector<int>&vis,vector<vector<int>>&adj){
    vis[i]=1;
    // cout<<i; 
    for(int node:adj[i]){
        if(!vis[i]){
            dfs2(node,vis,adj);
        }
    }
}

int Kosaraju(){
    stack<int>st;
    int n=10;
    vector<int>vis(n,0);

    vector<vector<int>>adj(n,vector<int>(n,0));

    dfs1(0,vis,st,adj);

    vector<vector<int>>adjT(n,vector<int>(n,0));
    for(int i=0;i<n;i++){
        for(int j:adj[i]){
            adjT[j].push_back(i);
        }
        vis[i]=0;
    }

    int scc=0;

    while(!st.empty()){
        int node=st.top();st.pop();
        if(!vis[node]){
            scc++;
            dfs2(node,vis,adj);
        }
    }
    return scc;
}

int main(){

}