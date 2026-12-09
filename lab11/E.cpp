#include <bits/stdc++.h>
using namespace std;
int p[200005], r[200005];
vector<int> g[200005];
int components[200005];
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

int main() {
   int n, m, x, y;
   cin >> n >> m;
   vector<bool> active(n + 1, false);
   for (int i = 1; i <= n; ++i) make_set(i);
   for (int i = 0; i < m; ++i){
      cin >> x >> y;
      g[x].push_back(y);
      g[y].push_back(x);
   }
   int comp = 0;
   for (int i = n; i >= 1; i--){
      active[i] = true;
      components[i] = comp;
      comp++;
      for (int& to: g[i]){
         if (active[to]){
            int a = find_set(i);
            int b = find_set(to);
            if (a != b){
               union_sets(i, to);
               comp--;
            }
         }
      }
   }
   for (int i = 1; i <= n; i++) cout << components[i] << '\n';
   return 0;
}
