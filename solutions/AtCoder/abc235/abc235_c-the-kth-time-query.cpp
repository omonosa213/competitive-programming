// The Kth Time Query
// https://atcoder.jp/contests/abc235/tasks/abc235_c

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; ll q; cin >> n >> q;
    vl a(n); for(ll & y : a) cin >> y;
    map<ll, vl> mp;
    for(int pos = 1; pos<=n; pos++){
        ll cand = a[pos-1];
        mp[cand].push_back(pos);
    }
    for(int i = 0 ; i < q; i++){
        ll cand, position; cin >> cand >> position;
        if(position > mp[cand].size()){
            cout << -1 << "\n";
        }
        else{
            cout << mp[cand][position-1] << "\n";
        }
    }
}
