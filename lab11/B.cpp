#include <bits/stdc++.h>
using namespace std;

int main() {
    int n; cin >> n;
    vector<int> v(n);
    int total_cost = 0;
    for (int i = 0; i < n; ++i){
        cin >> v[i];
        total_cost += v[i];
    }
    sort(v.begin(), v.end());
    total_cost += (n - 2) * v[0];
    cout << total_cost;
    return 0;
}
