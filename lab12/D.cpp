#include <bits/stdc++.h>
using namespace std;
int p[1005], r[1005];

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

struct Edge{
    public:
    int from, to;
    long long weight;
};

bool cmp_weight (const Edge& e1, const Edge& e2) {return e1.weight < e2.weight;}
int main() {
    int n, x, y, w;
    cin >> n;
    if (n == 1){
        cout << 0;
        return 0;
    }
    vector<pair<int, int>> v(n);
    for (int i = 1; i <= n; ++i) make_set(i);
    for (int i = 0; i < n; ++i){
        cin >> x >> y;
        v[i] = {x, y};
    }
    vector<Edge> edges;
    for (int i = 0; i < n; ++i){
        for (int j = i + 1; j < n; ++j){
            int from = i + 1;
            int to = j + 1;
            long long weight = abs(v[i].first - v[j].first) + abs(v[i].second - v[j].second); // abs(x_i - x_j) + abs(y_i - y_j)
            edges.push_back({from, to, weight});
        }
    }
    sort(edges.begin(), edges.end(), cmp_weight);

    for (const Edge& e: edges){
        int a = find_set(e.from);
        int b = find_set(e.to);
        if (a != b){
            union_sets(a, b);
            if (find_set(1) == find_set(n)){
                cout << e.weight;
                break;
            }
        }
    }
    return 0;
}
