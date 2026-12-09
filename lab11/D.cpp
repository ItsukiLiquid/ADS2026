#include <bits/stdc++.h>
using namespace std;
int p[5001], r[5001];
struct Edge{
    public:
    int from, to, cost;
};
void make_set(int i){
    p[i] = i;
    r[i] = 0;
}
int find_set(int i){
    if (i == p[i]) return i;
    return p[i] = find_set(p[i]);
}
void union_sets(int i, int j){
    i = find_set(i);
    j = find_set(j);
    if (i == j) return;
    if (r[i] < r[j]) swap(i, j);
    p[j] = i;
    if (r[i] == r[j]) r[i]++;
}
bool cmp(const Edge& e1, const Edge& e2) {return e1.cost < e2.cost;}
int main() {
    int n; cin >> n;
    vector<Edge> v;
    vector<vector<int>> g(n, vector<int>(n));
    for (int i = 1; i <= n; ++i) make_set(i);
    for (int i = 0; i < n; ++i){
        for (int j = 0; j < n; ++j){
            cin >> g[i][j];
            v.push_back({i, j, g[i][j]});
        }
    }
    sort(v.begin(), v.end(), cmp);
    int total_cost = 0;
    int processed = 0;
    for (const Edge& e: v){
        int a = find_set(e.from);
        int b = find_set(e.to);
        if (a != b){
            total_cost += e.cost;
            union_sets(a, b);
            processed++;
            if (processed == n - 1) break;
        }
    }
    cout << total_cost;
    return 0;
}
