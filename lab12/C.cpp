#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m; cin >> n >> m;
    int u, v;
    int airline[405][405];
    for (int i = 0; i < m; ++i){
        cin >> u >> v;
        airline[u][v] = true;
        airline[v][u] = true;
    }
    bool useRoads = airline[1][n];
    vector<int> dist(n + 1, -1);
    queue<int> q;
    dist[1] = 0;
    q.push(1);
    while (!q.empty()){
        int v = q.front(); q.pop();
        for (int to = 1; to <= n; ++to){
            bool sameType = useRoads ^ airline[v][to]; // useRoads means airline is unavailable: if airline is unavailable should be different from available from v->to
            if (to != v && dist[to] == -1 && sameType){
                dist[to] = dist[v] + 1;
                q.push(to);
            }
        }
    }
    cout << dist[n];
    return 0;
}
