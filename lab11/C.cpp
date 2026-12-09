#include <bits/stdc++.h>
using namespace std;
int r[1005], p[1005];

struct Edge{
    public:
    int from, to, cost;
};
bool cmp(const Edge& e1, const Edge& e2) {return e1.cost < e2.cost;}
void make_set(int i){
    p[i] = i;
    r[i] = 0;
}

int find_set(int v){
    if (v == p[v]) return v;
    return p[v] = find_set(p[v]);
}

void union_sets(int a, int b){
    a = find_set(a);
    b = find_set(b);
    if (a == b) return;
    if (r[a] < r[b]) swap(a, b);
    p[b] = a;
    if (r[b] == r[a]) r[a]++;
}
int getSize(string type, int big, int small){
    if (type == "big") return big;
    else if (type == "small") return small;
    return min(big, small);
}
int main() {
    int n, m, b, s, x, y, cost;
    cin >> n >> m >> b >> s;
    int total_cost = 0;
    vector<Edge> v;
    for (int i = 1; i <= n; ++i) make_set(i);
    string type;
    for (int i = 0; i < m; ++i){
        cin >> type >> x >> y >> cost;
        v.push_back({x, y, getSize(type, b, s) * cost});
    }
    sort(v.begin(), v.end(), cmp);
    for (const Edge& e: v){
        int a = find_set(e.from);
        int b = find_set(e.to);
        if (a != b){
            total_cost += e.cost;
            union_sets(a, b);
        }
    }
    cout << total_cost;
    return 0;
}
