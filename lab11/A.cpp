#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Segment{
    public:
    int l, r;
    ll cost;
};

bool cmp_cost(const Segment& s1, const Segment& s2) {return s1.cost < s2.cost;}
vector<Segment> segments;
int nxt[200005];
int find_next(int v){
    if (nxt[v] == v) return v;
    return nxt[v] = find_next(nxt[v]);
}

int main(){
    int n, m; cin >> n >> m;
    segments.resize(m);
    for (int i = 1; i <= n; ++i) nxt[i] = i;
    for (int i = 0; i < m; ++i){
        cin >> segments[i].l >> segments[i].r >> segments[i].cost;
        if (segments[i].l > segments[i].r) swap(segments[i].l, segments[i].r);
    }
    sort(segments.begin(), segments.end(), cmp_cost);
    ll ans = 0;
    for (const Segment& s: segments){
        int v = find_next(s.l);
        while (v < s.r){
            ans += s.cost;
            nxt[v] = find_next(v + 1);

            v = find_next(v);
        }
    }
    cout << ans;
    
    return 0;
}
