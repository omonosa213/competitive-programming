// Range Sums
// https://atcoder.jp/contests/abc238/tasks/abc238_e
// AI-assisted derivation of the prefix sum graph.
#include <bits/stdc++.h>
using namespace std;
#define ll long long

struct DSU {
    vector<int> parent, sz;

    DSU(int n) {
        parent.resize(n + 1);
        sz.assign(n + 1, 1);
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if (parent[x] == x) return x;
        return parent[x] = find(parent[x]);
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a == b) return false;

        if (sz[a] < sz[b]) swap(a, b);

        parent[b] = a;
        sz[a] += sz[b];

        return true;
    }

    int size(int x) {
        return sz[find(x)];
    }

    bool same(int a, int b) {
        return find(a) == find(b);
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, q; cin >> n >> q;
    DSU dsu(n);
    for(int i = 1; i <= q; i++){
        ll start, finish; cin >> start >> finish;
        dsu.unite(finish, start - 1);
    }
    if(dsu.same(n, 0)){
        cout << "Yes" << "\n";
    }
    else{
        cout << "No" << "\n";
    }

}
