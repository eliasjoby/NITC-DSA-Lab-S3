#include<iostream>
#include<bits/stdc++.h>

using namespace std;

int prims(vector<vector<int>>&adj){
    int n=adj.size();
    priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>>pq;
    vector<int>vis(n,0);

    pq.push({0,0});
    int sum=0;
    while(!pq.empty()){
        auto it=pq.top();pq.pop();
        int wt=it.first,node=it.second;
        if(vis[node])continue;

        vis[node]=1;
        sum+=wt;
        for(int i:adj[node]){
            int edgWt=i[0],adjN=i[1];
            if(!vis[i]){
                pq.push({edgWt,adjN});
            }
        }
    }
}

int main(){

}