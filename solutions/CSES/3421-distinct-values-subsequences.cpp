// Distinct Values Subsequences
// https://cses.fi/problemset/task/3421

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>

const ll MOD = 1e9 + 7;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    vl a(n); for(ll & y : a) cin >> y;
    map<ll,ll> mp;
    for(ll element : a){
        mp[element] += 1;
    }
    ll MOD = 1e9 + 7;
    ll prod = 1;
    for(auto & [element, value] : mp){
        ll mult = value + 1;
        prod = ((prod %MOD) * (mult % MOD))%MOD;
    }
    prod -=1;
    cout << prod << "\n";
}
