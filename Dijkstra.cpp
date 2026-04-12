#include<iostream>
#include<bits/stdc++.h>

using namespace std;

vector<int>dike(vector<vector<int>>&adj){
    int n=adj.size();
    priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>>pq;
    pq.push({0,0});//{dist,node}
    vector<int>dist(n,1e9);
    while(!pq.empty()){
        auto it=pq.top();pq.pop();
        int dis=it.first,node=it.second;
        if(dis>dist[node])continue;
        for(auto i:adj[node]){
            int wt=i[0],adjN=i[1];
            if(dis+wt<dist[adjN]){
                dist[adjN]=dis+wt;
                pq.push({dist[adjN],adjN});
            }
        }
    }
    return dist;
}

int main(){

}