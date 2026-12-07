#include <bits/stdc++.h>

// #include <iostream>
// #include <vector>
// #include <utility>
// #include <string>
// #include <queue>
// #include <algorithm>

using namespace std;

int n,m;
string path = "";
pair<int,int> A,B;
vector<string> grid;
vector<vector<bool>> visited;
vector<vector<char>> parent;


int dr[] = {-1, 1, 0, 0};
int dc[] = {0, 0, -1, 1};
char direction[] = {'U', 'D', 'L', 'R'};

void bfs(){
    visited[A.first][A.second] = true;

    queue<pair<int,int>> q;
    q.push(A);

    while(!q.empty()) {
        auto [r, c] = q.front();
        q.pop();
        if (r == B.first && c == B.second) {
            return;
        }
        for(int i = 0; i < 4; i++) {
            int nr = r + dr[i];
            int nc = c + dc[i];

            if(nr >= 0 && nr < n && 
                nc >= 0 && nc < m && 
                grid[nr][nc] != '#' && 
                !visited[nr][nc]) {
                    visited[nr][nc] = true;
                    parent[nr][nc] = direction[i];
                    q.push({nr, nc});
            }
        }
    }
}

int main(){
    cin >> n >> m;
    visited.assign(n, vector<bool>(m, false));
    parent.assign(n, vector<char>(m));
    grid.resize(n);

    for(int i=0; i<n; i++) {
        cin >> grid[i];
        for(int j=0; j<m; j++){
            if (grid[i][j] == 'A'){
                A.first = i;
                A.second = j;
            }
            if (grid[i][j] == 'B'){
                B.first = i;
                B.second = j;
            }
        }
    }

    bfs();
    if (!visited[B.first][B.second]) {
        cout << "NO\n";
        return 0;
    }
    int r = B.first, c = B.second;
    while (r != A.first || c != A.second) {
        char d = parent[r][c];
        path.push_back(d);
        if (d == 'U') r++;
        else if (d == 'D') r--;
        else if (d == 'L') c++;
        else if (d == 'R') c--;
    }
    reverse(path.begin(), path.end());

    cout << "YES\n";
    cout << path.size() << "\n";
    cout << path << "\n";

    return 0; 
}


