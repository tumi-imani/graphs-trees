// #include <bits/stdc++.h>

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int n;
vector<int> x,y,p;
vector<vector<int>> adj;
vector<bool> visited;

int dfs(int node) {
    visited[node] = true;
    int cows = 1;
    for (int neighbour : adj[node]) {
        if (!visited[neighbour]) {
            cows += dfs(neighbour);
        }
    }
    return cows;
}

int main(){
    freopen("moocast.in", "r", stdin);
    freopen("moocast.out", "w", stdout);

    cin >> n;
    x.resize(n);
    y.resize(n);
    p.resize(n);
    adj.resize(n);
    visited.assign(n, false);
    for(int i=0;i<n;i++){
        cin >> x[i] >> y[i] >> p[i];
    }

    for (int i=0;i<n;i++){
        for (int j=0;j<n;j++) {
            if (i == j) continue;
            int X = x[i] - x[j];
            int Y = y[i] - y[j];
            if (X*X + Y*Y <= p[i]*p[i]) {
                adj[i].push_back(j);
            }
        }
    }

    int reachable = 0;
    for (int i=0;i<n;i++) {
        for (int j=0;j<n;j++) visited[j] = false;
        int cows = dfs(i);
        reachable = max(reachable,cows);
    }
    cout << reachable << endl;
    
    return 0;
}
