// Colored Ball
// https://atcoder.jp/contests/abc329/tasks/abc329_f

#include <bits/stdc++.h>
using namespace std;
#define ll long long

void merge_sets(set<ll> & large, set<ll> & small){
    if(large.size() < small.size()){
        swap(large, small);
    }
    large.merge(small);
    small.clear();
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, q; cin >> n >> q;
    vector<set<ll>> vs(n+1);
    for(int i = 1; i <= n; i++){
        ll c; cin >> c;
        vs[i].insert(c);
    }
    for(int queries = 1; queries <= q; queries++){
        ll a, b; cin >> a >> b;
        merge_sets(vs[b], vs[a]);
        cout << vs[b].size() << "\n";

    }
}
